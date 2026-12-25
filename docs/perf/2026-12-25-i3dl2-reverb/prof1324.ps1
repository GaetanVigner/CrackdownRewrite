# Crackdown 2+2 profiles on Any360 0.1.1324 (port2\build-ready, bind-i3dl2-reverb 97e3c6d): "noreverb" skips the new
# XAudio I3DL2 reverb bind, "skipexp" skips only exp (not bound in Crackdown), so both arms take the same selecting route.
# Two profiled launches an arm, alternating, uncapped, city route, minimized, lot R lane ticket:
# --any360_profile_seconds=40 after 70 s, profile.txt / profile.csv kept as profile-<arm>-<n>.*. Every 10 s the five
# busiest processes go to procs.txt.
param([int]$Runs = 2, [int]$Seconds = 135, [int]$WindowStart = 70, [int]$WindowEnd = 130,
      [ValidateSet('G', 'R')][string]$Lot = 'R', [switch]$NoProfile, [int]$MaxReplace = 3)
$ErrorActionPreference = 'Stop'
. F:\Crackdown\tools\machine-lock.ps1
. F:\Crackdown\scratch\ports-handler\run-slots.ps1
$wt = 'F:\Crackdown\scratch\bind-ready-crackdown\port2'
$build = Join-Path $wt 'build-ready'
$logs = Join-Path $build 'logs'
New-Item -ItemType Directory -Force $logs | Out-Null
$out = 'F:\Crackdown\scratch\bind-ready-crackdown\prof1324'
New-Item -ItemType Directory -Force $out | Out-Null
$runsFile = Join-Path $out 'runs.txt'
$profRuns = Join-Path $out 'profile-runs.txt'
$disturbedFile = Join-Path $out 'disturbed.txt'
$procs = Join-Path $out 'procs.txt'
$log = Join-Path $out 'ab.log'
function Write-Step([string]$m) { "$(Get-Date -Format s) $m" | Tee-Object -FilePath $log -Append }
$mask = if ($Lot -eq 'G') { '0x0F00' } else { '0xF000' }
$device = if ($Lot -eq 'G') { 'NVIDIA' } else { 'Radeon' }
$common = @("--game_data_root=$wt\game\assets", "--user_data_root=$build\user_data", '--crackdown_skip_intro=true',
            '--any360_gpu=true', '--any360_sys_groups=stateless,files,objects,threads,memory,xam,input,audio',
            '--any360_input_script=12:start,16:a,20:a,24:a,28:a,32:a,40:a,50:a',
            "--any360_cpu_affinity=$mask", "--any360_gpu_device=$device", '--crackdown_frame_rate=0',
            '--vsync=false', '--any360_gpu_vblank_hz=1000', '--any360_xdk_unchecked=true',
            '--crackdown_d3d_query_get_data=false')
$variants = [ordered]@{
    noreverb = @('"--any360_xdk_skip=XAudio I3DL2 reverb"')
    skipexp  = @('--any360_xdk_skip=exp')
}

function Invoke-Launch([string]$v, [string]$tag, [string[]]$extra, [string]$file) {
    while (-not ($slot = Enter-RunSlot -Title "crackdown ready-natives ab $v $tag")) { Start-Sleep 20 }
    try {
        Invoke-WithMachineLock -Name "crackdown ready-natives ab $v $tag" -Lot $Lot -ScriptBlock {
            $cdLogsBefore = @(Get-ChildItem $logs -Filter 'crackdown_*.log' | ForEach-Object Name)
            $a = $common + $variants[$v] + $extra
            $p = Start-Process -FilePath (Join-Path $build 'crackdown.exe') -ArgumentList $a -WorkingDirectory $build -WindowStyle Minimized -PassThru
            $t0 = Get-Date
            $prev = @{}; Get-Process | ForEach-Object { $prev[$_.Id] = $_.TotalProcessorTime.TotalSeconds }
            $next = 10
            while (((Get-Date) - $t0).TotalSeconds -lt $Seconds -and -not $p.HasExited) {
                Start-Sleep -Milliseconds 500
                $s = ((Get-Date) - $t0).TotalSeconds
                if ($s -ge $next) {
                    $next += 10
                    $cur = @{}; $rows = foreach ($q in Get-Process) {
                        $c = $q.TotalProcessorTime.TotalSeconds; $cur[$q.Id] = $c
                        $d = if ($prev.ContainsKey($q.Id)) { $c - $prev[$q.Id] } else { 0 }
                        [pscustomobject]@{ n = "$($q.ProcessName)($($q.Id))"; d = $d; id = $q.Id }
                    }
                    $prev = $cur
                    # CPU seconds outside the game over the last 10 s: more than 10 (one core) inside the compared
                    # window marks the launch DISTURBED.
                    $outside = ($rows | Where-Object { $_.id -ne $p.Id -and $_.id -ne 0 } | Measure-Object d -Sum).Sum
                    $mark = ''
                    if ($s -ge ($WindowStart + 9) -and $s -le ($WindowEnd + 1) -and $outside -gt 10) { $script:disturbed = $true; $mark = ' DISTURBED' }
                    $top = ($rows | Sort-Object d -Descending | Select-Object -First 5 | ForEach-Object { '{0} {1:N1}s' -f $_.n, $_.d }) -join ', '
                    "$v $tag t=$([int]$s)s outside=$('{0:N1}' -f $outside)s${mark}: $top" | Out-File $procs -Append -Encoding utf8
                }
            }
            $exited = $p.HasExited
            $mb = ''
            if (-not $exited) { $mb = [math]::Round((Get-Process -Id $p.Id).PrivateMemorySize64 / 1MB); Stop-Process -Id $p.Id -Force }
            Start-Sleep -Seconds 2
            $newLog = Get-ChildItem $logs -Filter 'crackdown_*.log' | Where-Object { $cdLogsBefore -notcontains $_.Name } | Sort-Object LastWriteTime | Select-Object -Last 1
            $kept = Join-Path $out "$v-$tag-$($newLog.Name)"
            Copy-Item $newLog.FullName $kept
            if ($script:disturbed -and -not $extra.Count) { "=== $v ($(Split-Path $kept -Leaf))" | Out-File $disturbedFile -Append -Encoding utf8 }
            else { "=== $v ($(Split-Path $kept -Leaf))" | Out-File $file -Append -Encoding utf8 }
            $skip = (Select-String -Path $kept -Pattern 'any360_xdk_skip|left to its own code by' | Select-Object -First 1).Line
            $m = (Select-String -Path $kept -Pattern 'allowed \(mask' | Select-Object -Last 1).Line
            $cap = (Select-String -Path $kept -Pattern 'present mode' | Select-Object -First 1).Line
            Write-Step "$v $tag log=$(Split-Path $kept -Leaf) exited=$exited private=${mb}MB$(if ($script:disturbed) { ' DISTURBED' })"
            Write-Step "$v $tag skip: $skip"
            Write-Step "$v $tag mask: $(if ($m -match 'mask 0x[0-9A-Fa-f]+') { $Matches[0] } else { 'not found' }); $cap"
            if ($extra.Count) {
                foreach ($f in 'profile.txt', 'profile.csv') {
                    $src = Join-Path $logs $f
                    if (Test-Path $src) { Move-Item -Force $src (Join-Path $out "profile-$v-$tag.$($f.Split('.')[1])") }
                    else { Write-Step "$v ${tag}: $f not written" }
                }
            }
        }
    } finally { Exit-RunSlot $slot }
}

Write-Step "exe $(Get-Item (Join-Path $build 'crackdown.exe') | ForEach-Object LastWriteTime); $Runs a variant, $Seconds s, window $WindowStart-$WindowEnd s, mask $mask, $device, lot $Lot"
foreach ($i in 1..$Runs) {
    foreach ($v in $variants.Keys) {
        $script:disturbed = $false
        Invoke-Launch $v "p$i" @('--any360_profile_seconds=40', '--any360_profile_after=70') $profRuns
    }
}
Write-Step 'done'
