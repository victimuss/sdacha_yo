$ErrorActionPreference = "Stop"

Set-Location $PSScriptRoot

if (-not (Test-Path ".\\build")) {
  New-Item -ItemType Directory -Path ".\\build" | Out-Null
}

g++ -std=c++17 -O2 -Wall -Wextra -pedantic `
  -o ".\\build\\terminal.exe" `
  ".\\src\\main.cpp"

if ($LASTEXITCODE -ne 0) {
  Write-Host "Build failed with exit code $LASTEXITCODE"
  exit $LASTEXITCODE
}

Write-Host "Built: build\\terminal.exe"

