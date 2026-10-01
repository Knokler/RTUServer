param(
    [string]$Compiler = "$env:USERPROFILE\.platformio\packages\toolchain-atmelavr\bin\avr-g++.exe"
)

$ErrorActionPreference = 'Stop'
$projectRoot = Split-Path $PSScriptRoot -Parent
$headerDirectory = Join-Path $projectRoot 'lib\EthernetBackend'
$scratch = Join-Path ([IO.Path]::GetTempPath()) ('powerswitch-ethernet-' + [guid]::NewGuid())
New-Item -ItemType Directory -Path $scratch | Out-Null

try {
    Set-Content -LiteralPath (Join-Path $scratch 'UIPEthernet.h') -Value @'
#pragma once
#ifdef TEST_WIZNET_INCLUDED
#error Both Ethernet libraries included
#endif
#define TEST_UIP_INCLUDED 1
enum EthernetHardwareStatus { EthernetNoHardware, EthernetENC28J60 };
'@
    Set-Content -LiteralPath (Join-Path $scratch 'Ethernet.h') -Value @'
#pragma once
#ifdef TEST_UIP_INCLUDED
#error Both Ethernet libraries included
#endif
#define TEST_WIZNET_INCLUDED 1
enum EthernetHardwareStatus { EthernetNoHardware, EthernetW5100, EthernetW5200, EthernetW5500 };
'@

    $cases = @(
        @{ Name='Default preserves ENC28J60'; Define=$null; Guard='TEST_UIP_INCLUDED'; Chip='EthernetENC28J60'; Wrong=$null; Invalid=$false },
        @{ Name='Explicit ENC28J60'; Define='NET_ETH_ENC28J60'; Guard='TEST_UIP_INCLUDED'; Chip='EthernetENC28J60'; Wrong=$null; Invalid=$false },
        @{ Name='W5100 selects only Ethernet'; Define='NET_ETH_W5100'; Guard='TEST_WIZNET_INCLUDED'; Chip='EthernetW5100'; Wrong='EthernetW5500'; Invalid=$false },
        @{ Name='W5500 selects only Ethernet'; Define='NET_ETH_W5500'; Guard='TEST_WIZNET_INCLUDED'; Chip='EthernetW5500'; Wrong='EthernetW5100'; Invalid=$false },
        @{ Name='Invalid selector rejected'; Define='99'; Invalid=$true },
        @{ Name='Misspelled selector rejected'; Define='NET_ETH_W510'; Invalid=$true }
    )
    $failures = 0
    foreach ($case in $cases) {
        $source = "#include <EthernetBackend.h>`n"
        if (-not $case.Invalid) {
            $source += "#ifndef $($case.Guard)`n#error Incorrect library selected`n#endif`n"
            $source += ('static_assert(EthernetBackend::matchesHardware(' + $case.Chip + '), "Expected hardware rejected");') + "`n"
            $source += 'static_assert(!EthernetBackend::matchesHardware(EthernetNoHardware), "Missing hardware accepted");' + "`n"
            if ($case.Wrong) {
                $source += ('static_assert(!EthernetBackend::matchesHardware(' + $case.Wrong + '), "Wrong hardware accepted");') + "`n"
            }
        }
        $sourceFile = Join-Path $scratch 'selection.cpp'
        Set-Content -LiteralPath $sourceFile -Value $source
        $arguments = @('-std=gnu++11','-mmcu=atmega328p','-fsyntax-only',"-I$headerDirectory","-I$scratch")
        if ($case.Define) { $arguments += "-DETHERNET_BACKEND=$($case.Define)" }
        $output = & $Compiler @arguments $sourceFile 2>&1
        $code = $LASTEXITCODE
        $passed = if ($case.Invalid) { $code -ne 0 -and ($output -join "`n") -match 'Unsupported ETHERNET_BACKEND' } else { $code -eq 0 }
        if ($passed) { Write-Output "PASS: $($case.Name)" }
        else { $failures++; Write-Output "FAIL: $($case.Name)"; Write-Output $output }
    }
    if ($failures -gt 0) { throw "$failures Ethernet backend checks failed" }
} finally {
    $resolved = [IO.Path]::GetFullPath($scratch)
    $tempRoot = [IO.Path]::GetFullPath([IO.Path]::GetTempPath()).TrimEnd('\') + '\'
    if ($resolved.StartsWith($tempRoot, [StringComparison]::OrdinalIgnoreCase) -and
        [IO.Path]::GetFileName($resolved).StartsWith('powerswitch-ethernet-')) {
        Remove-Item -LiteralPath $resolved -Recurse -Force
    }
}
