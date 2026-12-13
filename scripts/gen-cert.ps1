param(
    [Parameter(Mandatory = $true)][string]$Host_,
    [string]$Out = "."
)
$openssl = (Get-Command openssl -ErrorAction SilentlyContinue).Source
if (-not $openssl) { $openssl = "C:\Program Files\Git\usr\bin\openssl.exe" }
if (-not (Test-Path $openssl)) { throw "openssl не знайдено: встановіть Git for Windows або OpenSSL" }
New-Item -ItemType Directory -Force -Path $Out | Out-Null
if ($Host_ -match '^[0-9.]+$') { $san = "IP:$Host_,IP:127.0.0.1,IP:10.0.2.2,DNS:localhost" } else { $san = "DNS:$Host_,IP:127.0.0.1,IP:10.0.2.2,DNS:localhost" }
& $openssl req -x509 -newkey rsa:2048 -nodes -sha256 -days 825 `
    -keyout (Join-Path $Out "server.key") -out (Join-Path $Out "server.crt") `
    -subj "/CN=$Host_" -addext "subjectAltName=$san"
Write-Host "Створено server.crt та server.key (SAN: $san)"
