param([string]$Sdk="$PSScriptRoot\..\Adanos-Core\sdk",[string]$OutDir="$PSScriptRoot\dist",
      [ValidatePattern('^[0-9]+\.[0-9]+\.[0-9]+$')][string]$Version='0.1.1')
$ErrorActionPreference='Stop'
& "$PSScriptRoot\build.ps1" -Sdk $Sdk
. "$Sdk\Pack.ps1"
New-AdanosArchive $OutDir "Adanos-FPS-$Version" @{
    'AdanosPlugins/AdanosFPS.dll'="$PSScriptRoot\build\AdanosFPS.dll"
    'AdanosFPS.ini.example'="$PSScriptRoot\AdanosFPS.ini"
    'AdanosDocs/FPS.md'="$PSScriptRoot\README.md"
}
