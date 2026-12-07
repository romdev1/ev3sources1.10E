param(
  [string]$ModDir  = "$PSScriptRoot\..\rootfs\home\root\lms2012\sys\mod",
  [string]$OutDir  = "$PSScriptRoot\..\decompiled\mod",
  [string]$Project = "$env:LOCALAPPDATA\Temp\opencode\ev3ghidra",
  [string]$Scripts = "$PSScriptRoot\ghidra_scripts",
  [string]$Ghidra  = "C:\Users\romdev\Downloads\ghidra_12.2_PUBLIC_20261016\ghidra_12.2_PUBLIC"
)

New-Item -ItemType Directory -Force -Path $OutDir | Out-Null
$headless = Join-Path $Ghidra "support\analyzeHeadless.bat"

$mods = Get-ChildItem $ModDir -Filter *.ko | Sort-Object Name
foreach ($m in $mods) {
    $stem = [IO.Path]::GetFileNameWithoutExtension($m.Name)
    $cOut = Join-Path $OutDir "$stem`_decompiled.c"
    $dOut = Join-Path $OutDir "$stem`_disasm.txt"
    if ((Test-Path $cOut) -and (Test-Path $dOut)) {
        Write-Host "skip $stem (already done)"
        continue
    }
    Write-Host "=== $stem ==="
    & $headless $Project ev3proj -import $m.FullName -overwrite `
        -scriptPath $Scripts `
        -postScript DecompileAll.java $OutDir $stem `
        -postScript DisasmAll.java $dOut 2>&1 |
        Select-String -Pattern "DecompileAll:|DisasmAll wrote|ERROR" |
        ForEach-Object { Write-Host "   " $_.Line }
}
Write-Host "batch finished"
