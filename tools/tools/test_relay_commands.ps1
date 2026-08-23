$ip = "192.168.1.104"
$port = 5020

function Send-NetPowerCommand {
    param([string]$Command)

    $client = [System.Net.Sockets.TcpClient]::new()
    $client.ReceiveTimeout = 5000
    $client.SendTimeout = 5000

    try {
        $client.Connect($ip, $port)

        $stream = $client.GetStream()

        $writer = [System.IO.StreamWriter]::new($stream)
        $writer.NewLine = "`n"
        $writer.AutoFlush = $true

        $reader = [System.IO.StreamReader]::new($stream)

        $writer.WriteLine($Command)

        $response = $reader.ReadLine()

        Write-Host ""
        Write-Host "COMMAND : $Command"
        Write-Host "RESPONSE: $response"
    }
    catch {
        Write-Host ""
        Write-Host "COMMAND : $Command"
        Write-Host "ERROR   : $($_.Exception.Message)"
    }
    finally {
        $client.Close()
    }
}

Write-Host "NET POWER RTU RELAY COMMAND TEST"

Send-NetPowerCommand "PING"
Start-Sleep -Seconds 1

Send-NetPowerCommand "GET RELAYS"
Start-Sleep -Seconds 1

Send-NetPowerCommand "SET R1 ON"
Start-Sleep -Seconds 1
Send-NetPowerCommand "GET RELAYS"
Start-Sleep -Seconds 1

Send-NetPowerCommand "SET R1 OFF"
Start-Sleep -Seconds 1
Send-NetPowerCommand "GET RELAYS"
Start-Sleep -Seconds 1

Send-NetPowerCommand "TOGGLE R1"
Start-Sleep -Seconds 1
Send-NetPowerCommand "GET RELAYS"
Start-Sleep -Seconds 1

Send-NetPowerCommand "TOGGLE R1"
Start-Sleep -Seconds 1
Send-NetPowerCommand "GET RELAYS"
Start-Sleep -Seconds 1

Send-NetPowerCommand "PING"