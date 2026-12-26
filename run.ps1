# Build (only if needed) with -O2 and run AgriAdvisor from the project root
$ErrorActionPreference = "Stop"
Set-Location $PSScriptRoot

$sources = @(
    "src/main.cpp",
    "src/core/file_store.cpp",
    "src/core/input.cpp",
    "src/core/rule_engine.cpp",
    "src/core/auth.cpp",
    "src/ui/farmer_menu.cpp",
    "src/ui/expert_menu.cpp",
    "src/ui/admin_menu.cpp",
    "src/ui/demo_menu.cpp"
)
$exe = "advisor.exe"

$needsBuild = -not (Test-Path $exe)
if (-not $needsBuild) {
    $exeTime = (Get-Item $exe).LastWriteTime
    $watchFiles = @(Get-ChildItem -Path "include" -Recurse -File) + @($sources | ForEach-Object { Get-Item $_ })
    if ($watchFiles | Where-Object { $_.LastWriteTime -gt $exeTime }) {
        $needsBuild = $true
    }
}

if ($needsBuild) {
    Write-Host "Building AgriAdvisor (-O2)..." -ForegroundColor Cyan
    & g++ -std=c++17 -O2 -Wall -Wextra -Iinclude @sources -o $exe
    if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }
}

if ($args -contains "--test") {
    Write-Host "Building & running tests..." -ForegroundColor Cyan
    & g++ -std=c++17 -O2 -Wall -Wextra -Iinclude tests/tests.cpp -o tests.exe
    if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }
    & .\tests.exe
    exit $LASTEXITCODE
}

& .\$exe
