param([string]$Toolchain = "$env:USERPROFILE\.platformio\packages\toolchain-atmelavr\bin")
$ErrorActionPreference = 'Stop'
$project = Split-Path $PSScriptRoot -Parent
$output = Join-Path $project '.pio\status-simulation'
New-Item -ItemType Directory -Path $output -Force | Out-Null
$compiler = Join-Path $Toolchain 'avr-g++.exe'
$debugger = Join-Path $Toolchain 'avr-gdb.exe'
$includes = @('tools/status-tests', 'lib/SerialDiagnostics')
$sources = @('tools/status-tests/main.cpp', 'lib/SerialDiagnostics/SerialDiagnostics.cpp')
$elf = Join-Path $output 'status-tests.elf'
$arguments = @('-std=gnu++11', '-g', '-Os', '-mmcu=atmega328p', '-DPOWER_STATUS_LOG_ENABLED=1', '-DPOWER_SERIAL_DIAGNOSTICS=1')
foreach ($path in $includes) { $arguments += '-I' + (Join-Path $project $path) }
foreach ($path in $sources) { $arguments += Join-Path $project $path }
$arguments += @('-o', $elf)
& $compiler @arguments
if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }
# AVR GDB's simulator does not initialize the flash copy of .data correctly.
# Restore SRAM after startup's copy and before clearing BSS/running constructors.
& (Join-Path $Toolchain 'avr-objcopy.exe') -O binary -j .data $elf (Join-Path $output 'data.bin')
if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }
$commands = Join-Path $output 'verify.gdb'
$symbol = & (Join-Path $Toolchain 'avr-nm.exe') $elf | Select-String ' __data_start$'
if (!$symbol) { throw 'Missing SRAM data address' }
$dataAddress = '0x' + (($symbol.Line -split '\s+')[0])
@'
target sim
load
break __do_clear_bss
run
restore data.bin binary DATA_LOAD_ADDRESS
break tests_done
continue
printf "STATUS assertions: %u, failures: %u, first failure line: %u\n", testsRun, failures, firstFailureLine
if failures != 0
  quit 1
end
quit 0
'@.Replace('DATA_LOAD_ADDRESS', $dataAddress) | Set-Content -LiteralPath $commands -Encoding ascii
Push-Location $output
try {
    $log = & $debugger -batch -x $commands $elf 2>&1
    $result = $LASTEXITCODE
    $log | Write-Output
    if (($log -join "`n") -notmatch 'STATUS assertions: [1-9][0-9]*, failures: 0,') { $result = 1 }
} finally { Pop-Location }
exit $result
