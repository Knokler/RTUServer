param([string]$Toolchain = "$env:USERPROFILE\.platformio\packages\toolchain-atmelavr\bin")
$ErrorActionPreference = 'Stop'
$project = Split-Path $PSScriptRoot -Parent
$output = Join-Path $project '.pio\mqtt-simulation'
New-Item -ItemType Directory -Path $output -Force | Out-Null
$compiler = Join-Path $Toolchain 'avr-g++.exe'
$debugger = Join-Path $Toolchain 'avr-gdb.exe'
$includes = @('tools/mqtt-tests/fakes', 'lib/MqttTransport', 'lib/MqttConfig',
    'lib/CommandParser', 'lib/CommandProcessor', 'lib/CoreTypes', 'lib/StateBuilder',
    'lib/DeviceController', 'lib/RelayChannel', 'lib/ConfigStorage', 'lib/SerialDiagnostics')
$sources = @('tools/mqtt-tests/main.cpp', 'lib/MqttTransport/MqttTransport.cpp',
    'lib/CommandParser/CommandParser.cpp', 'lib/CommandProcessor/CommandProcessor.cpp',
    'lib/StateBuilder/StateBuilder.cpp', 'lib/DeviceController/DeviceController.cpp',
    'lib/RelayChannel/RelayChannel.cpp', 'lib/ConfigStorage/ConfigStorage.cpp')
$elf = Join-Path $output 'mqtt-tests.elf'
# The fake broker keeps publications/strings in SRAM: run the expanded suite on
# the 8 KB AVR target. Production Uno/Nano memory is checked by PlatformIO builds.
$arguments = @('-std=gnu++11', '-g', '-Os', '-mmcu=atmega2560', '-DPOWER_MQTT_ENABLED=1', '-DPOWER_STATUS_LOG_ENABLED=0')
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
disable 1
break tests_done
continue
printf "MQTT assertions: %u, failures: %u, first failure line: %u\n", testsRun, failures, firstFailureLine
if failures != 0 || testsRun != 57
  quit 1
end
quit 0
'@.Replace('DATA_LOAD_ADDRESS', $dataAddress) | Set-Content -LiteralPath $commands -Encoding ascii
Push-Location $output
try {
    $log = & $debugger -batch -x $commands $elf 2>&1
    $result = $LASTEXITCODE
    $log | Write-Output
    if (($log -join "`n") -notmatch 'MQTT assertions: [1-9][0-9]*, failures: 0,') { $result = 1 }
} finally { Pop-Location }
exit $result
