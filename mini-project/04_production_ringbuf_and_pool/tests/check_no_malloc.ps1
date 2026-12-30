# Zero-Malloc CI Gate — Mini-Project 04
$ErrorActionPreference = "Stop"
$root = Split-Path -Parent $PSScriptRoot
$hdr  = Join-Path $root "include"
$rbC  = Join-Path $root "src\ringbuf.c"
$mpC  = Join-Path $root "src\mempool.c"
$test = Join-Path $PSScriptRoot "test_mp04.c"

if (-not (Test-Path $rbC) -or -not (Test-Path $mpC)) {
    Write-Host "[ERROR] Missing src/ringbuf.c or src/mempool.c — hãy tự cài đặt trước khi chạy gate!" -ForegroundColor Red
    exit 1
}

$rbO = Join-Path $PSScriptRoot "ringbuf.o"
$mpO = Join-Path $PSScriptRoot "mempool.o"
$exe = Join-Path $PSScriptRoot "test_mp04.exe"

Write-Host "1) Compiling ringbuf.o & mempool.o with -Wall -Wextra -Werror -O2..."
gcc -std=c11 -Wall -Wextra -Werror -O2 -I"$hdr" -c "$rbC" -o "$rbO"
if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }
gcc -std=c11 -Wall -Wextra -Werror -O2 -I"$hdr" -c "$mpC" -o "$mpO"
if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }

Write-Host "2) Checking forbidden heap symbols (malloc/calloc/realloc/free)..."
$badSyms = nm -u "$rbO" "$mpO" | Select-String -Pattern "\b(malloc|calloc|realloc|free)\b"
if ($badSyms) {
    Write-Host "[FAIL] Forbidden heap symbol found:" -ForegroundColor Red
    $badSyms | Write-Host
    exit 1
}

Write-Host "3) Linking & running 1M-byte RingBuf + 100k MemPool stress tests..."
gcc -std=c11 -Wall -Wextra -Werror -O2 -I"$hdr" "$rbO" "$mpO" "$test" -o "$exe"
if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }
& "$exe"
$rc = $LASTEXITCODE
Remove-Item "$rbO", "$mpO", "$exe" -Force -ErrorAction SilentlyContinue
if ($rc -ne 0) { exit $rc }
Write-Host "[PASS] Zero-Malloc Gate & All Stress Tests PASSED!" -ForegroundColor Green
