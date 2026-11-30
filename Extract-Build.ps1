$ErrorActionPreference = "Stop"
$encoded = Join-Path $PSScriptRoot "prebuilt/build.zip.b64"
$zip = Join-Path $PSScriptRoot "memomind-voice-capture-0.1.0-build.zip"
$expected = ((Get-Content -LiteralPath (Join-Path $PSScriptRoot "prebuilt/SHA256.txt") -Raw).Trim() -split "\s+")[0]
$bytes = [Convert]::FromBase64String([System.IO.File]::ReadAllText($encoded))
$stream = [System.IO.MemoryStream]::new($bytes)
try {
    $actual = (Get-FileHash -InputStream $stream -Algorithm SHA256).Hash
} finally {
    $stream.Dispose()
}
if ($actual -ne $expected) { throw "Build ZIP checksum mismatch" }
[System.IO.File]::WriteAllBytes($zip, $bytes)
Push-Location -LiteralPath (Join-Path $PSScriptRoot "prebuilt")
try {
    Expand-Archive -LiteralPath $zip -DestinationPath "import" -Force
} finally {
    Pop-Location
}
Write-Output "In Studio import prebuilt/import/memomind-voice-capture.gmp (clear the phone component)."
