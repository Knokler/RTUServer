$ErrorActionPreference = "Stop"

$ProjectPath = "C:\Users\knokl\OneDrive\Документы\PlatformIO\Projects\Power_Switch"
$Ip = "192.168.1.104"
$Port = 5020

Set-Location $ProjectPath

Write-Host "================================"
Write-Host "NETPOWER RTU TEST"
Write-Host "================================"

Write-Host ""
Write-Host "[1] BUILD TEST"
pio run

if ($LASTEXITCODE -ne 0) {
    Write-Host "BUILD FAILED"
    exit 1
}

Write-Host "BUILD OK"

function Send-NetPowerCommand {
    param(
        [string]$Command
    )

    $client = [System.Net.Sockets.TcpClient]::new()
    $client.ReceiveTimeout = 3000
    $client.SendTimeout = 3000

    try {
        $client.Connect($Ip, $Port)

        $stream = $client.GetStream()

        $writer = [System.IO.StreamWriter]::new($stream)
        $writer.NewLine = "`n"
        $writer.AutoFlush = $true

        $reader = [System.IO.StreamReader]::new($stream)

        $writer.WriteLine($Command)

        return $reader.ReadLine()
    }
    finally {
        $client.Close()
    }
}

function Assert-Equals {
    param(
        [string]$Name,
        [string]$Expected,
        [string]$Actual
    )

    if ($Actual -ne $Expected) {
        Write-Host "FAIL: $Name"
        Write-Host "EXPECTED: $Expected"
        Write-Host "ACTUAL:   $Actual"
        exit 1
    }

    Write-Host "PASS: $Name"
}

function Assert-Contains {
    param(
        [string]$Name,
        [string]$ExpectedPart,
        [string]$Actual
    )

    if ($Actual -notlike "*$ExpectedPart*") {
        Write-Host "FAIL: $Name"
        Write-Host "EXPECTED PART: $ExpectedPart"
        Write-Host "ACTUAL:        $Actual"
        exit 1
    }

    Write-Host "PASS: $Name"
}

Write-Host ""
Write-Host "[2] TCP COMMAND TESTS"

$response = Send-NetPowerCommand "PING"
Assert-Equals "PING" "OK PONG" $response

$response = Send-NetPowerCommand "GET INFO"
Assert-Contains "GET INFO" "OK INFO" $response

$response = Send-NetPowerCommand "GET HEALTH"
Assert-Contains "GET HEALTH" "OK HEALTH" $response

$response = Send-NetPowerCommand "GET RELAYS"
Assert-Contains "GET RELAYS" "OK RELAYS" $response

$response = Send-NetPowerCommand "GET CONFIG"
Assert-Contains "GET CONFIG" "OK CONFIG" $response

$response = Send-NetPowerCommand "MODE ALL NC"
Assert-Contains "MODE ALL NC" "OK CONFIG" $response

$response = Send-NetPowerCommand "GET CONFIG"
Assert-Contains "GET CONFIG AFTER MODE ALL NC" "MASK=0x0F" $response

$response = Send-NetPowerCommand "SET R1 ON"
Assert-Equals "SET R1 ON" "OK R1 ON" $response

$response = Send-NetPowerCommand "SET R4 ON"
Assert-Equals "SET R4 ON" "OK R4 ON" $response

$response = Send-NetPowerCommand "GET RELAYS"
Assert-Contains "GET RELAYS AFTER SET" "R1=ON" $response
Assert-Contains "GET RELAYS AFTER SET R4" "R4=ON" $response

$response = Send-NetPowerCommand "TOGGLE R1"
Assert-Contains "TOGGLE R1" "OK R1" $response

$response = Send-NetPowerCommand "TOGGLE R4"
Assert-Contains "TOGGLE R4" "OK R4" $response

Write-Host ""
Write-Host "[3] ERROR COMMAND TESTS"

$response = Send-NetPowerCommand "SET R0 ON"
Assert-Equals "SET R0 ON" "ERR INVALID RELAY" $response

$response = Send-NetPowerCommand "SET R5 ON"
Assert-Equals "SET R5 ON" "ERR INVALID RELAY" $response

$response = Send-NetPowerCommand "SET R1 BAD"
Assert-Equals "SET R1 BAD" "ERR INVALID STATE" $response

$response = Send-NetPowerCommand "MODE R1 BAD"
Assert-Equals "MODE R1 BAD" "ERR MODE USE NC OR NO" $response

$response = Send-NetPowerCommand "BAD COMMAND"
Assert-Equals "BAD COMMAND" "ERR UNKNOWN COMMAND" $response

Write-Host ""
Write-Host "================================"
Write-Host "ALL TESTS PASSED"
Write-Host "================================"