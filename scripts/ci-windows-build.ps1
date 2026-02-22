param([string]$OutputLog = "build.log")

Set-StrictMode -Version Latest
$ErrorActionPreference = "Stop"

if (Test-Path build) { Remove-Item -Recurse -Force build }
New-Item -ItemType Directory -Path build | Out-Null
Push-Location build

$cmakeArgs = @('-G', 'Visual Studio 17 2022', '-A', 'x64', '..')
Write-Output "Running: cmake $($cmakeArgs -join ' ')" | Tee-Object -FilePath "../$OutputLog" -Append
cmake @cmakeArgs 2>&1 | Tee-Object -FilePath "../$OutputLog" -Append

Write-Output "Building solution (Release)..." | Tee-Object -FilePath "../$OutputLog" -Append
cmake --build . --config Release -- /m:1 2>&1 | Tee-Object -FilePath "../$OutputLog" -Append

Pop-Location
Write-Output "Build finished. Logs at $OutputLog" | Tee-Object -FilePath $OutputLog -Append
