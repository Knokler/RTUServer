$ip = "192.168.1.104"
$port = 5020

function Send-NetPowerCommand {
    param(
        [string]$Command
    )

    $client = [System.Net.Sockets.TcpClient]::new()
    $client.ReceiveTimeout = 3000
    $client.SendTimeout = 3000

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

        return $response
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

Write-Host "NET POWER RTU PROTOCOL TEST"
Write-Host "IP: $ip"
Write-Host "PORT: $port"

Send-NetPowerCommand "PING"
Send-NetPowerCommand "GET INFO"
Send-NetPowerCommand "GET HEALTH"
Send-NetPowerCommand "GET RELAYS"
Send-NetPowerCommand "GET CONFIG"