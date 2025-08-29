$ErrorActionPreference = 'Stop'
$toolsDir   = "$(Split-Path -parent $MyInvocation.MyCommand.Definition)"
$zipUrl     = 'https://github.com/AUSP59/HyperGrid-AI/releases/download/v0.1.0/HyperGrid-AI-0.1.0-win64.zip'
$zipPath    = Join-Path $toolsDir 'hypergrid.zip'
Get-ChocolateyWebFile -FileFullPath $zipPath -Url $zipUrl
Get-ChocolateyUnzip -FileFullPath $zipPath -Destination $toolsDir
