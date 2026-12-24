# Starts bench2.ps1 at -At (HH:mm today) once no game process runs and no run slot is held; logs the real start time.
param([string]$At = '03:20')
$out = 'F:\Crackdown\scratch\bind-ready-crackdown\bench2'
New-Item -ItemType Directory -Force $out | Out-Null
$log = Join-Path $out 'ab.log'
$start = [datetime]::ParseExact($At, 'HH:mm', $null)
while ((Get-Date) -lt $start) { Start-Sleep 10 }
$games = 'crackdown', 'mirrorsedge', 'fable2', 'codbo', 'simpsons', 'tdu', 'svr'
while ($true) {
    $running = @(Get-Process -ErrorAction SilentlyContinue | Where-Object { $games -contains $_.ProcessName })
    $slots = @(Get-ChildItem 'F:\Crackdown\scratch\ports-handler\run-slots' -Filter 'slot*.lock' -ErrorAction SilentlyContinue)
    if (-not $running.Count -and -not $slots.Count) { break }
    "$(Get-Date -Format s) pre-check: waiting ($(@($running | ForEach-Object { "$($_.ProcessName)($($_.Id))" }) -join ', '); slots $($slots.Count))" | Out-File $log -Append -Encoding utf8
    Start-Sleep 20
}
"$(Get-Date -Format s) pre-check: no game running, no slot held: series starts" | Out-File $log -Append -Encoding utf8
& 'F:\Crackdown\scratch\bind-ready-crackdown\bench2.ps1' -Lot R
"exit $LASTEXITCODE" | Out-File $log -Append -Encoding utf8
