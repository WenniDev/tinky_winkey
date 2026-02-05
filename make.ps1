$vcvarsPath = "C:\Program Files (x86)\Microsoft Visual Studio\18\BuildTools\VC\Auxiliary\Build\vcvarsall.bat"
if (-not (Test-Path $vcvarsPath)) {
    Write-Error "Could not find vcvarsall.bat at: $vcvarsPath"
    exit 1
}

$scriptDir = Split-Path -Parent $MyInvocation.MyCommand.Path
cmd /c "`"$vcvarsPath`" x64 >nul 2>&1 && cd /d `"$scriptDir`" && nmake /nologo $args"
exit $LASTEXITCODE
