$ErrorActionPreference = "Stop"
$encoded = Join-Path $PSScriptRoot "prebuilt/build.zip.b64"
$zip = Join-Path $PSScriptRoot "memomind-voice-capture-0.1.0-build.zip"
$expected = ((Get-Content (Join-Path $PSScriptRoot "prebuilt/SHA256.txt") -Raw).Trim() -split "\s+")[0]
[System.IO.File]::WriteAllBytes($zip, [Convert]::FromBase64String([System.IO.File]::ReadAllText($encoded)))
if ((Get-FileHash $zip -Algorithm SHA256).Hash.ToLowerInvariant() -ne $expected) { throw "Build ZIP checksum mismatch" }
Expand-Archive -LiteralPath $zip -DestinationPath (Join-Path $PSScriptRoot "prebuilt/import") -Force
Write-Output "In Studio import prebuilt/import/memomind-voice-capture.gmp (clear the phone component)."
