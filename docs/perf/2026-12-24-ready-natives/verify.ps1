# Untimed in-game check of the new binds (and GetData with its flag): one minimized launch on the city route, both
# sides compared (--any360_xdk_verify=true). Run slot from the Ports handler; lot and cores as given.
param([string]$Lot = 'R', [long]$Affinity = 0xF000, [string]$Device = 'Radeon', [int]$Seconds = 170)
$ErrorActionPreference = 'Stop'
. F:\Crackdown\tools\machine-lock.ps1
$repo = 'F:\Crackdown\scratch\bind-ready-crackdown\port2'
$route = '--any360_input_script=12:start,16:a,20:a,24:a,28:a,32:a,40:a,50:a'
$v = "--any360_xdk_verify=true --any360_xdk_unchecked=true --crackdown_d3d_query_get_data=true $route"
$block = [scriptblock]::Create(@"
& '$repo\tools\any360-ab.ps1' -Build '$repo\build-ready' -Seconds $Seconds -Affinity $Affinity -Device $Device -Variants @('$v') *> 'F:\Crackdown\scratch\bind-ready-crackdown\verify.out'
"@)
Invoke-Unlocked -Lot $Lot -GameRun -Name 'crackdown-ready verify' -ScriptBlock $block
