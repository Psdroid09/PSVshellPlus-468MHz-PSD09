param(
    [string]$MSBuild = "MSBuild.exe",
    [string]$SdkRoot = $env:SCE_PSP2_SDK_DIR
)
$ErrorActionPreference = "Stop"
if (-not $SdkRoot) { throw "Set SCE_PSP2_SDK_DIR to an authorized installed Sony SDK." }
foreach ($tool in @("armlibgen.exe","psp2snc.exe","vdsuite-pubprx.exe")) {
    if (-not (Test-Path (Join-Path $SdkRoot "host_tools/build/bin/$tool"))) { throw "Missing SDK tool: $tool" }
}
$env:SCE_PSP2_SDK_DIR = $SdkRoot
$null = Get-Command $MSBuild -ErrorAction Stop
$root = Split-Path -Parent $PSScriptRoot
Push-Location $root
try {
    $out = Join-Path $root "dist"
    if (Test-Path $out) { throw "Remove or rename existing dist to avoid packaging stale output." }
    $started = [DateTime]::UtcNow
    # The SDK's PSVita Visual Studio integration must already be installed.
    & $MSBuild "PSVshellPlus.sln" /t:Rebuild /p:Configuration=Release /p:Platform=PSVita /m:1
    if ($LASTEXITCODE -ne 0) { throw "Vita build failed: $LASTEXITCODE" }
    $outputs = @{}
    foreach ($name in @("PSVshellPlus_Kernel.skprx","PSVshellPlus_Shell.suprx")) {
        $matches = @(Get-ChildItem -Path $root -Recurse -File -Filter $name |
            Where-Object { $_.LastWriteTimeUtc -ge $started })
        if ($matches.Count -ne 1) { throw "Expected exactly one freshly built $name; got $($matches.Count)." }
        if ($matches[0].Length -lt 256) { throw "Invalid output: $name" }
        $bytes = [System.IO.File]::ReadAllBytes($matches[0].FullName)
        if ($bytes[0] -ne 0x53 -or $bytes[1] -ne 0x43 -or $bytes[2] -ne 0x45 -or $bytes[3] -ne 0x00) {
            throw "Output does not have an SCE header: $name"
        }
        $outputs[$name] = $matches[0].FullName
    }
    New-Item -ItemType Directory -Path $out | Out-Null
    foreach ($name in $outputs.Keys) { Copy-Item $outputs[$name] (Join-Path $out $name) }
    Copy-Item "PSVshellPlus_Shell/psvshell_plugin.rco" $out
    Get-ChildItem $out -File | Get-FileHash -Algorithm SHA256 |
        ForEach-Object { "$($_.Hash.ToLower())  $([IO.Path]::GetFileName($_.Path))" } |
        Set-Content (Join-Path $out "SHA256SUMS.txt") -Encoding ascii
    Write-Host "Build outputs staged in $out. Hardware validation still required."
} finally {
    Pop-Location
}
