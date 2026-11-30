param(
  [string]$PioEnv = "xiao_c6",
  [switch]$NoBuild,
  [string]$Out = "release\plane-radar-v3.bin"
)
$ErrorActionPreference = "Stop"
Set-Location (Split-Path $PSScriptRoot -Parent)

if (-not $NoBuild) {
  py -3.11 -m platformio run -e $PioEnv
  if ($LASTEXITCODE -ne 0) { throw "Build failed" }
}
py -3.11 -m platformio run -e $PioEnv -t merge
if ($LASTEXITCODE -ne 0) { throw "Merge failed" }

$merged = ".pio\build\$PioEnv\firmware-merged.bin"
if (-not (Test-Path $merged)) { throw "Expected merged image not found: $merged" }

New-Item -ItemType Directory -Force (Split-Path $Out) | Out-Null
Copy-Item $merged $Out -Force
Write-Host "Wrote $Out"
Write-Host "Flash at offset 0x0 with chip ESP32-C6, 4MB flash (Web Serial flasher)."