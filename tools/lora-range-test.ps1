# ---------- Настройки ----------
$PortName = "COM11"     # Замени на свой COM-порт
$BaudRate = 9600       # Укажи скорость, на которой всё заработало
$DelayMs = 500         # Интервал между сообщениями
$PayloadLength = 40    # Длина тестового заполнения

# ---------- Открытие порта ----------
$port = [System.IO.Ports.SerialPort]::new(
    $PortName,
    $BaudRate,
    [System.IO.Ports.Parity]::None,
    8,
    [System.IO.Ports.StopBits]::One
)

$port.Handshake = [System.IO.Ports.Handshake]::None
$port.Encoding = [System.Text.Encoding]::ASCII
$port.NewLine = "`r`n"
$port.WriteTimeout = 3000

try {
    $port.Open()

    Write-Host "LoRa range test started"
    Write-Host "Port: $PortName"
    Write-Host "Speed: $BaudRate"
    Write-Host "Interval: $DelayMs ms"
    Write-Host "Stop: Ctrl+C"
    Write-Host ""

    [long]$sequence = 1
    $payload = "ABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789"
    
    while ($true) {
        $testData = ""

        while ($testData.Length -lt $PayloadLength) {
            $testData += $payload
        }

        $testData = $testData.Substring(0, $PayloadLength)

        $timestamp = Get-Date -Format "HH:mm:ss.fff"

        $message = "SEQ={0:D8};TIME={1};DATA={2}" -f `
            $sequence,
            $timestamp,
            $testData

        $port.WriteLine($message)

        Write-Host "TX: $message"

        $sequence++

        Start-Sleep -Milliseconds $DelayMs
    }
}
catch {
    Write-Error "COM error: $($_.Exception.Message)"
}
finally {
    if ($null -ne $port) {
        if ($port.IsOpen) {
            $port.Close()
        }

        $port.Dispose()
    }

    Write-Host "COM port closed"
}