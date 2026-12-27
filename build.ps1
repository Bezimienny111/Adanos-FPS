# SPDX-License-Identifier: MPL-2.0
param([string]$Sdk="$PSScriptRoot\..\Adanos-Core\sdk")
$ErrorActionPreference='Stop'
& "$Sdk\build.ps1" -Root $PSScriptRoot -Name AdanosFPS
Push-Location "$PSScriptRoot\build"
try {
    & cl /nologo /std:c++20 /O2 /EHsc /utf-8 /W4 /WX /MD /DUNICODE /D_UNICODE /DNOMINMAX ..\Tests.cpp /Fe:Tests.exe
    if($LASTEXITCODE){throw 'FPS test build failed'}
    & .\Tests.exe
    if($LASTEXITCODE){throw 'FPS test failed'}
} finally {Pop-Location}
