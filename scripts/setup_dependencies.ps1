# SAAB Dependencies Setup Script (PowerShell)
# Run this script to download required header-only dependencies

$ErrorActionPreference = "Stop"

$projectRoot = Split-Path -Parent (Split-Path -Parent $PSScriptRoot)
if (-not $projectRoot) {
    $projectRoot = (Get-Location).Path
}

Write-Host "Setting up dependencies for SAAB..." -ForegroundColor Cyan
Write-Host "Project root: $projectRoot"

# Create directories
$gladDir = Join-Path $projectRoot "src\glad"
$stbDir = Join-Path $projectRoot "src\render"

New-Item -ItemType Directory -Force -Path $gladDir | Out-Null

# Download glad (OpenGL 4.5 Core)
Write-Host "`nDownloading GLAD (OpenGL 4.5 Core)..." -ForegroundColor Yellow

$gladHeaderUrl = "https://raw.githubusercontent.com/Dav1dde/glad/glad2/include/glad/gl.h"
$gladSourceUrl = "https://raw.githubusercontent.com/AiMiDi/glad/master/src/glad.c"

# For OpenGL 4.5 Core, we'll use the pre-generated files from glad2
# Alternative: Generate from https://glad.dav1d.de/ with these settings:
# - Language: C/C++
# - Specification: OpenGL
# - API gl: Version 4.5
# - Profile: Core
# - Generate a loader: Yes

Write-Host "NOTE: GLAD files need to be generated manually." -ForegroundColor Red
Write-Host "Please visit https://glad.dav1d.de/ and generate with these settings:" -ForegroundColor White
Write-Host "  - Language: C/C++"
Write-Host "  - Specification: OpenGL"
Write-Host "  - API gl: Version 4.5"
Write-Host "  - Profile: Core"
Write-Host "  - Generate a loader: Yes"
Write-Host "Then place glad.h and glad.c in: $gladDir"

# Download stb_image
Write-Host "`nDownloading stb_image.h..." -ForegroundColor Yellow
$stbImageUrl = "https://raw.githubusercontent.com/nothings/stb/master/stb_image.h"
$stbImagePath = Join-Path $stbDir "stb_image.h"

try {
    Invoke-WebRequest -Uri $stbImageUrl -OutFile $stbImagePath
    Write-Host "Downloaded stb_image.h to $stbImagePath" -ForegroundColor Green
} catch {
    Write-Host "Failed to download stb_image.h: $_" -ForegroundColor Red
    Write-Host "Please manually download from: $stbImageUrl"
}

Write-Host "`nSetup complete!" -ForegroundColor Cyan
Write-Host "Next steps:"
Write-Host "  1. Generate and add GLAD files (see instructions above)"
Write-Host "  2. Run: cmake -B build -S ."
Write-Host "  3. Run: cmake --build build"
