param(
    [string]$BuildRoot = "$env:LOCALAPPDATA\PowerSwitch\build",
    [string]$Objdump = "$env:USERPROFILE\.platformio\packages\toolchain-gccarmnoneeabi\bin\arm-none-eabi-objdump.exe"
)
$ErrorActionPreference = 'Stop'
$profiles = @('bluepill_w5500', 'bluepill_w5500_mqtt',
              'bluepill_w5500_mqtt_adc', 'bluepill_w5500_mqtt_adc6')
foreach ($profile in $profiles) {
    $buildDirectory = Join-Path $BuildRoot $profile
    $map = Get-Content -LiteralPath (Join-Path $buildDirectory 'firmware.map') -Raw
    if ($map -notmatch '(?m)^FLASH\s+0x08000000\s+0x0000fc00\s') {
        throw "$profile linker does not reserve the final 1 KiB Flash page"
    }
    $objects = @(Get-ChildItem -LiteralPath $buildDirectory -Recurse -Filter 'stm32_eeprom.c.o')
    if ($objects.Count -ne 1) { throw "$profile EEPROM object missing or ambiguous" }
    $disassembly = & $Objdump -d $objects[0].FullName
    if ($LASTEXITCODE -ne 0) { throw "$profile objdump failed" }
    $text = $disassembly -join "`n"
    if ($text -notmatch '0x0800fc00' -or $text -match '0x0801fc00') {
        throw "$profile EEPROM address is outside the reserved page"
    }
    $firmware = & $Objdump -d --disassemble=eeprom_buffer_fill (Join-Path $buildDirectory 'firmware.elf')
    if ($LASTEXITCODE -ne 0 -or ($firmware -join "`n") -notmatch '0x0800fc00') {
        throw "$profile linked firmware does not read the reserved EEPROM page"
    }
    Write-Output "PASS: $profile Flash limit 0x0800FC00, EEPROM address 0x0800FC00"
}
