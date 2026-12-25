# FPS-target series (render scale 2, host MSAA 4, single tile off/on): lot R then lot G, each under its own AB ticket,
# after Fable II's two quiet checks (the Ports handler's order), with no run slot taken.
$q = 'F:\Crackdown\any360-machine.queue', 'F:\Crackdown\any360-machine-radeon.queue'
$slots = 'F:\Crackdown\scratch\ports-handler\run-slots'
function Get-FableTickets { @(Get-ChildItem $q -ErrorAction SilentlyContinue | Where-Object Name -match 'fable') }
"$(Get-Date -Format s) waiting for Fable's first check (pid 8132)"
while (Get-Process -Id 8132 -ErrorAction SilentlyContinue) { Start-Sleep 10 }
while (Get-FableTickets) { Start-Sleep 10 }
"$(Get-Date -Format s) first check done; waiting up to 15 min for the second"
$t0 = Get-Date; $seen = $false
while (((Get-Date) - $t0).TotalMinutes -lt 15) {
    if (Get-FableTickets) { $seen = $true; break }
    Start-Sleep 10
}
if ($seen) {
    "$(Get-Date -Format s) second check queued: $((Get-FableTickets)[0].Name)"
    while (Get-FableTickets) { Start-Sleep 10 }
    "$(Get-Date -Format s) second check done"
} else { "$(Get-Date -Format s) no second check in 15 min" }
while (@(Get-ChildItem $slots -Filter '*.lock' -ErrorAction SilentlyContinue).Count) { Start-Sleep 10 }
"$(Get-Date -Format s) run slots empty"
New-Item -ItemType File -Force F:\Crackdown\scratch\bind-ready-crackdown\timed.go | Out-Null
foreach ($lot in 'R', 'G') {
    "$(Get-Date -Format s) target lot $lot"
    & powershell -NoProfile -ExecutionPolicy Bypass -File F:\Crackdown\scratch\bind-ready-crackdown\ab1324.ps1 -Set target -Lot $lot
    "$(Get-Date -Format s) target lot $lot exit $LASTEXITCODE"
    if ($LASTEXITCODE) { exit $LASTEXITCODE }
}
