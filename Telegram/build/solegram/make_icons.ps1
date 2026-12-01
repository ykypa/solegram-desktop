# Solegram: renders the app icons from the brand logo geometry.
# Usage (from repository root): powershell -ExecutionPolicy Bypass -File Telegram\build\solegram\make_icons.ps1
# Uses only System.Drawing (built into Windows), no extra tools.

param(
    [string]$ArtDir = (Join-Path $PSScriptRoot '..\..\Resources\art')
)

$ErrorActionPreference = 'Stop'
Add-Type -AssemblyName System.Drawing

$bg = [Drawing.ColorTranslator]::FromHtml('#FF5B3A')
$sun = [Drawing.ColorTranslator]::FromHtml('#FFF2EF')
$lines = [Drawing.ColorTranslator]::FromHtml('#FFCEC4')

# Logo in the 108x108 adaptive icon space (same as Android sg_icon_fg_sunset).
function Add-Capsule($path, [double]$x1, [double]$x2, [double]$y1, [double]$y2) {
    $r = ($y2 - $y1) / 2
    $path.StartFigure()
    $path.AddArc([single]($x1 - $r), [single]$y1, [single](2 * $r), [single](2 * $r), 90, 180)
    $path.AddArc([single]($x2 - $r), [single]$y1, [single](2 * $r), [single](2 * $r), 270, 180)
    $path.CloseFigure()
}

function New-Icon([int]$size, [double]$circle, [double]$markScale) {
    # $circle: side of the rounded square as a fraction of the canvas.
    # $markScale: how many 108-space units the square side spans.
    $bmp = New-Object Drawing.Bitmap $size, $size, ([Drawing.Imaging.PixelFormat]::Format32bppArgb)
    $g = [Drawing.Graphics]::FromImage($bmp)
    $g.SmoothingMode = [Drawing.Drawing2D.SmoothingMode]::AntiAlias
    $g.PixelOffsetMode = [Drawing.Drawing2D.PixelOffsetMode]::HighQuality
    $g.CompositingQuality = [Drawing.Drawing2D.CompositingQuality]::HighQuality
    $g.Clear([Drawing.Color]::Transparent)

    $d = $size * $circle
    $o = ($size - $d) / 2
    # Rounded square as on Android launchers: radius 20 of the visible 72.
    $brush = New-Object Drawing.SolidBrush $bg
    $r = $d * 20.0 / 72.0
    $box = New-Object Drawing.Drawing2D.GraphicsPath
    $box.AddArc([single]$o, [single]$o, [single](2 * $r), [single](2 * $r), 180, 90)
    $box.AddArc([single]($o + $d - 2 * $r), [single]$o, [single](2 * $r), [single](2 * $r), 270, 90)
    $box.AddArc([single]($o + $d - 2 * $r), [single]($o + $d - 2 * $r), [single](2 * $r), [single](2 * $r), 0, 90)
    $box.AddArc([single]$o, [single]($o + $d - 2 * $r), [single](2 * $r), [single](2 * $r), 90, 90)
    $box.CloseFigure()
    $g.FillPath($brush, $box)

    $k = $d / $markScale
    $g.TranslateTransform([single]($size / 2), [single]($size / 2))
    $g.ScaleTransform([single]$k, [single]$k)
    $g.TranslateTransform(-54, -54)

    $p = New-Object Drawing.Drawing2D.GraphicsPath
    Add-Capsule $p 38.345 69.655 59.115 63.765
    Add-Capsule $p 45.165 62.835 66.555 71.205
    $g.FillPath((New-Object Drawing.SolidBrush $lines), $p)

    # Half sun: arc radius 18.6 centered (54, 55.395), flat bottom at y 56.635
    # with small 1.24 rounded corners.
    $s = New-Object Drawing.Drawing2D.GraphicsPath
    $s.StartFigure()
    $s.AddArc([single](54 - 18.6), [single](55.395 - 18.6), [single]37.2, [single]37.2, 180, 180)
    $s.AddArc([single](72.6 - 2.48), [single](55.395 - 1.24), [single]2.48, [single]2.48, 0, 90)
    $s.AddLine([single]71.36, [single]56.635, [single]36.64, [single]56.635)
    $s.AddArc([single]35.4, [single](55.395 - 1.24), [single]2.48, [single]2.48, 90, 90)
    $s.CloseFigure()
    $g.FillPath((New-Object Drawing.SolidBrush $sun), $s)

    $g.Dispose()
    return $bmp
}

function Save-Png($bmp, $name) {
    $bmp.Save((Join-Path $ArtDir $name), [Drawing.Imaging.ImageFormat]::Png)
}

# Same visual margin as the upstream icons: ~94% of the canvas.
# Small sizes get a larger mark so it stays readable.
function Get-MarkScale([int]$size) {
    if ($size -le 24) { return 56.0 } elseif ($size -le 48) { return 64.0 } else { return 72.0 }
}

$pngs = @{
    'icon16.png' = 16; 'icon16@2x.png' = 32;
    'icon32.png' = 32; 'icon32@2x.png' = 64;
    'icon48.png' = 48; 'icon48@2x.png' = 96;
    'icon64.png' = 64; 'icon64@2x.png' = 128;
    'icon128.png' = 128; 'icon128@2x.png' = 256;
    'icon256.png' = 256; 'icon256@2x.png' = 512;
    'icon512.png' = 512; 'icon512@2x.png' = 1024;
}
foreach ($name in $pngs.Keys) {
    $size = $pngs[$name]
    $bmp = New-Icon $size 0.94 (Get-MarkScale $size)
    Save-Png $bmp $name
    $bmp.Dispose()
}

$bmp = New-Icon 256 0.94 72.0; Save-Png $bmp 'logo_256.png'; $bmp.Dispose()
$bmp = New-Icon 256 1.0 72.0; Save-Png $bmp 'logo_256_no_margin.png'; $bmp.Dispose()
$bmp = New-Icon 1024 1.0 72.0; Save-Png $bmp 'icon_round512@2x.png'; $bmp.Dispose()

# Windows .ico with PNG-compressed entries.
$icoSizes = @(16, 20, 24, 32, 40, 48, 64, 128, 256)
$images = foreach ($size in $icoSizes) {
    $bmp = New-Icon $size 0.94 (Get-MarkScale $size)
    $ms = New-Object IO.MemoryStream
    $bmp.Save($ms, [Drawing.Imaging.ImageFormat]::Png)
    $bmp.Dispose()
    , $ms.ToArray()
}
$out = New-Object IO.MemoryStream
$w = New-Object IO.BinaryWriter $out
$w.Write([uint16]0); $w.Write([uint16]1); $w.Write([uint16]$icoSizes.Count)
$offset = 6 + 16 * $icoSizes.Count
for ($i = 0; $i -lt $icoSizes.Count; $i++) {
    $size = $icoSizes[$i]
    $dim = if ($size -ge 256) { 0 } else { $size }
    $w.Write([byte]$dim); $w.Write([byte]$dim); $w.Write([byte]0); $w.Write([byte]0)
    $w.Write([uint16]1); $w.Write([uint16]32)
    $w.Write([uint32]$images[$i].Length); $w.Write([uint32]$offset)
    $offset += $images[$i].Length
}
foreach ($img in $images) { $w.Write($img) }
$w.Flush()
[IO.File]::WriteAllBytes((Join-Path $ArtDir 'icon256.ico'), $out.ToArray())

Write-Host "Icons written to $ArtDir"
