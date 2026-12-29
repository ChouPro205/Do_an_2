# Build mot bai (hoac tat ca) cho ATmega16 bang avr-gcc.
#
# Cach dung (chay tu thu muc goc repo):
#   powershell -ExecutionPolicy Bypass -File tools\build.ps1 firmware\labs\01_gpio_led
#   powershell -ExecutionPolicy Bypass -File tools\build.ps1 -All
#   ... -FCpu 8000000UL     (chi khi da doi fuse sang thach anh 8 MHz)
#   ... -LcdI2C             (LCD gan module I2C PCF8574 thay cho LCD song song cam J7)
#
# Neu thu muc bai co file cflags.txt thi cac co trong do duoc them vao khi bien dich.
#
# avr-gcc lay tu PATH, neu khong co thi tim trong goi Arduino AVR (Arduino IDE).
# Ket qua: <thu muc bai>\build\<ten bai>.hex

param(
    [string]$Project,
    [switch]$All,
    [string]$FCpu = '1000000UL',
    [switch]$LcdI2C
)

$ErrorActionPreference = 'Stop'
$root   = Split-Path $PSScriptRoot -Parent
$common = Join-Path $root 'firmware\common'

function Find-Tool([string]$name) {
    $cmd = Get-Command $name -ErrorAction SilentlyContinue
    if ($cmd) { return $cmd.Source }
    $ard = Join-Path $env:LOCALAPPDATA 'Arduino15\packages\arduino\tools\avr-gcc'
    if (Test-Path $ard) {
        $f = Get-ChildItem $ard -Recurse -Filter "$name.exe" | Select-Object -First 1
        if ($f) { return $f.FullName }
    }
    throw "Khong tim thay $name. Cai Arduino IDE (goi Arduino AVR Boards) hoac avr-gcc."
}

$gcc     = Find-Tool 'avr-gcc'
$ar      = Find-Tool 'avr-ar'
$objcopy = Find-Tool 'avr-objcopy'
$size    = Find-Tool 'avr-size'

$cflags = @('-mmcu=atmega16', "-DF_CPU=$FCpu", '-Os', '-std=gnu99',
            '-Wall', '-Wextra', '-ffunction-sections', '-fdata-sections',
            "-I$common")
if ($LcdI2C) { $cflags += '-DLCD_USE_I2C=1' }

function Build-One([string]$dir) {
    $dir  = (Resolve-Path $dir).Path
    $name = Split-Path $dir -Leaf
    $out  = Join-Path $dir 'build'
    New-Item -ItemType Directory -Force $out | Out-Null

    # Co rieng cua tung bai (vi du tests\test_lcd_i2c luon can LCD_USE_I2C=1)
    $extra = @()
    $ef = Join-Path $dir 'cflags.txt'
    if (Test-Path $ef) { $extra = @((Get-Content $ef -Raw).Trim() -split '\s+' | Where-Object { $_ -and $cflags -notcontains $_ }) }

    # Thu vien dung chung dong goi thanh libkit.a: linker chi lay file nao duoc goi toi
    $objs = @()
    foreach ($c in Get-ChildItem $common -Filter *.c) {
        $o = Join-Path $out ($c.BaseName + '.o')
        & $gcc @cflags @extra -c $c.FullName -o $o
        if ($LASTEXITCODE) { throw "Loi bien dich $($c.Name)" }
        $objs += $o
    }
    $lib = Join-Path $out 'libkit.a'
    if (Test-Path $lib) { Remove-Item $lib }
    & $ar rcs $lib @objs
    if ($LASTEXITCODE) { throw 'Loi tao libkit.a' }

    $src = @(Get-ChildItem $dir -Filter *.c | ForEach-Object { $_.FullName })
    $elf = Join-Path $out "$name.elf"
    $hex = Join-Path $out "$name.hex"
    & $gcc @cflags @extra @src -o $elf "-Wl,--gc-sections,-Map=$out\$name.map" "-L$out" -lkit
    if ($LASTEXITCODE) { throw "Loi build $name" }
    & $objcopy -O ihex -R .eeprom $elf $hex
    Write-Host "== $name ==" -ForegroundColor Cyan
    & $size --format=avr --mcu=atmega16 $elf
}

if ($All) {
    $dirs = @(Get-ChildItem (Join-Path $root 'firmware\labs') -Directory) +
            @(Get-ChildItem (Join-Path $root 'firmware\tests') -Directory)
    foreach ($d in $dirs) { Build-One $d.FullName }
} elseif ($Project) {
    Build-One $Project
} else {
    Write-Host 'Dung: build.ps1 <thu muc bai>   hoac   build.ps1 -All'
    exit 1
}
