param(
  [string]$Project = "$env:LOCALAPPDATA\Temp\opencode\ev3ghidra",
  [string]$Scripts = "$PSScriptRoot\ghidra_scripts",
  [string]$Ghidra  = "C:\Users\romdev\Downloads\ghidra_12.2_PUBLIC_20261016\ghidra_12.2_PUBLIC",
  [string]$Root    = "$PSScriptRoot\..",
  [string]$OutDir  = "$PSScriptRoot\..\decompiled\lib"
)

New-Item -ItemType Directory -Force -Path $OutDir | Out-Null
$headless = Join-Path $Ghidra "support\analyzeHeadless.bat"

$targets  = @()
$targets += Get-ChildItem (Join-Path $Root "rootfs\home\root\lms2012\source") -Filter *.o
$targets += Get-ChildItem (Join-Path $Root "rootfs\home\root\lms2012\sys\lib") -Filter *.so
$targets += Get-ChildItem (Join-Path $Root "rootfs\home\root\lms2012\sys") -Filter uf2d

foreach ($t in $targets) {
    $stem = [IO.Path]::GetFileNameWithoutExtension($t.Name)
    $cOut = Join-Path $OutDir "$stem`_decompiled.c"
    $dOut = Join-Path $OutDir "$stem`_disasm.txt"
    if ((Test-Path $cOut) -and (Test-Path $dOut)) {
        Write-Host "skip $stem"
        continue
    }
    Write-Host "=== $stem ==="
    & $headless $Project ev3proj -import $t.FullName -overwrite `
        -scriptPath $Scripts `
        -postScript DecompileAll.java $OutDir $stem `
        -postScript DisasmAll.java $dOut 2>&1 |
        Select-String -Pattern "DecompileAll:|DisasmAll wrote|ERROR REPORT|Analysis succeeded" |
        ForEach-Object { Write-Host "   " $_.Line }
}
Write-Host "batch finished"
