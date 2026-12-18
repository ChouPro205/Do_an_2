# Nap chuong trinh vao ATmega16 qua USBasp bang avrdude.
# CHI doc chip ID / fuse va ghi Flash. Script KHONG BAO GIO ghi fuse hay lock bit.
#
# Cach dung (chay tu thu muc goc repo):
#   powershell -ExecutionPolicy Bypass -File tools\flash.ps1 -Read
#   powershell -ExecutionPolicy Bypass -File tools\flash.ps1 firmware\labs\01_gpio_led
#
# Truoc khi nap: chi cap MOT nguon 5V (neu da cam adapter thi bo jumper cap nguon
# tren USBasp), cap ISP dung chieu (chan 1 = MOSI).

param(
    [string]$Project,
    [switch]$Read
)

$ErrorActionPreference = 'Stop'

function Find-Avrdude {
    $cmd = Get-Command avrdude -ErrorAction SilentlyContinue
    if ($cmd) { return @{ exe = $cmd.Source; conf = $null } }
    $tools = Join-Path $env:LOCALAPPDATA 'Arduino15\packages\arduino\tools\avrdude'
    $exe  = Get-ChildItem $tools -Recurse -Filter avrdude.exe  -ErrorAction SilentlyContinue | Select-Object -First 1
    $conf = Get-ChildItem $tools -Recurse -Filter avrdude.conf -ErrorAction SilentlyContinue | Select-Object -First 1
    if (-not $exe) { throw 'Khong tim thay avrdude.exe' }
    return @{ exe = $exe.FullName; conf = $conf.FullName }
}

$ad   = Find-Avrdude
# -B 32: SCK cham (~30 kHz) vi chip dang chay RC noi 1 MHz va chan RESET co tu C7 10uF
$base = @('-c', 'usbasp', '-p', 'm16', '-B', '32')
if ($ad.conf) { $base = @('-C', $ad.conf) + $base }

if ($Read) {
    # Chi DOC: chip signature (1E 94 03) va fuse hien tai.
    & $ad.exe @base -U lfuse:r:-:h -U hfuse:r:-:h
    exit $LASTEXITCODE
}

if (-not $Project) {
    Write-Host 'Dung: flash.ps1 -Read   hoac   flash.ps1 <thu muc bai>'
    exit 1
}

$dir  = (Resolve-Path $Project).Path
$name = Split-Path $dir -Leaf
$hex  = Join-Path $dir "build\$name.hex"
if (-not (Test-Path $hex)) { throw "Chua co $hex. Chay tools\build.ps1 $Project truoc." }

# -e: chip erase; ghi Flash roi avrdude tu verify. Khong co -U lfuse/hfuse/lock.
& $ad.exe @base -e -U "flash:w:${hex}:i"
exit $LASTEXITCODE
