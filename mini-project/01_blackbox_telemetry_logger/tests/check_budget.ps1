# Embedded CI Memory Budget Gate — Mini-Project 01
$ErrorActionPreference = "Stop"
$root = Split-Path -Parent $PSScriptRoot
$src  = Join-Path $root "src\blackbox.c"
$hdr  = Join-Path $root "include"
$test = Join-Path $PSScriptRoot "test_blackbox.c"

if (-not (Test-Path $src)) {
    Write-Host "[ERROR] Missing $src — hãy tự viết src/blackbox.c trước khi chạy gate!" -ForegroundColor Red
    exit 1
}

$obj = Join-Path $PSScriptRoot "blackbox.o"
$exe = Join-Path $PSScriptRoot "test_blackbox.exe"

Write-Host "1) Compiling blackbox.o with -Wall -Wextra -Werror..."
gcc -std=c11 -Wall -Wextra -Werror -Os -I"$hdr" -c "$src" -o "$obj"
if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }

Write-Host "2) Checking forbidden heap symbols (malloc/calloc/realloc/free)..."
$badSyms = nm -u "$obj" | Select-String -Pattern "\b(malloc|calloc|realloc|free)\b"
if ($badSyms) {
    Write-Host "[FAIL] Forbidden heap symbol found:" -ForegroundColor Red
    $badSyms | Write-Host
    exit 1
}

Write-Host "3) Auditing section sizes in blackbox.o..."
$secText = size -A "$obj"
$secText | Write-Host
function Get-SecSize([string]$name) {
    $line = $secText | Select-String -Pattern "^$name\s+(\d+)"
    if ($line) { return [int]$line.Matches[0].Groups[1].Value }
    return 0
}
$dataSz   = Get-SecSize "\.data"
$rodataSz = (Get-SecSize "\.rdata") + (Get-SecSize "\.rodata")
$bssSz    = Get-SecSize "\.bss"

Write-Host ("   Summary -> .data={0} B | .rodata/.rdata={1} B | .bss={2} B" -f $dataSz, $rodataSz, $bssSz)
if ($dataSz -gt 64)   { Write-Host "[FAIL] .data > 64 B! Move LUT to const (.rodata) and buffer to .bss." -ForegroundColor Red; exit 1 }
if ($rodataSz -lt 512){ Write-Host "[FAIL] .rodata/.rdata < 512 B! Place 256-entry int16_t sin LUT as static const." -ForegroundColor Red; exit 1 }
if ($bssSz -lt 3072)  { Write-Host "[FAIL] .bss < 3072 B! Place 256-frame TelemetryFrame_t buffer in .bss." -ForegroundColor Red; exit 1 }

Write-Host "4) Linking & running unit tests..."
gcc -std=c11 -Wall -Wextra -Werror -Os -I"$hdr" "$obj" "$test" -lm -o "$exe"
if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }
& "$exe"
$rc = $LASTEXITCODE
Remove-Item "$obj", "$exe" -Force -ErrorAction SilentlyContinue
if ($rc -ne 0) { exit $rc }
Write-Host "[PASS] Memory Budget Gate & All Unit Tests PASSED!" -ForegroundColor Green
