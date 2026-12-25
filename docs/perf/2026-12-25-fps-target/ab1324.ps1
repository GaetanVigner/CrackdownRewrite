# Crackdown A/Bs on Any360 0.1.1324 (port2\build-ready, fork/main 8887928's exe), one set a call:
#   getdata: --crackdown_d3d_query_get_data false (off) against true (on); render scale 1, host MSAA 1.
#   msaa:    --any360_msaa_samples=1 (off) against 4 (on), both at --any360_render_scale=2 (the owner's target setting).
#   tile:    --crackdown_single_tile_scene false (off) against true (on); render scale 1, host MSAA 1.
#   target:  the FPS-target setting (render scale 2, host MSAA 4), single-tile scene off against on; output per lot.
# The arms differ only by that flag (no skip list, the default binds). Uncapped (--crackdown_frame_rate=0, --vsync=false,
# --any360_gpu_vblank_hz=1000), city route, minimized, alternating off/on, killed at -Seconds; compare -WindowStart..
# -WindowEnd s. Every 10 s the five busiest processes go to procs.txt; a launch with more than one core of outside load
# in the window is DISTURBED and replaced (at most -MaxReplace an arm). The timed series holds one -Lane AB ticket after a
# free-RAM check (10 GB). Then, unless -NoShot, one untimed launch an arm, on its own lane R ticket,
# writes the frame at -ShotAt s (-ShotOnly: those launches alone; -HitchOnly: one untimed launch an arm on lane R with
# --any360_hitch_trace_ms=-HitchMs, reports in hitch-<arm>\) (--any360_gpu_screenshot, then the .go file) to shot-<arm>.png.
param([Parameter(Mandatory)][ValidateSet('getdata', 'msaa', 'tile', 'target')][string]$Set,
      [int]$Runs = 5, [int]$Seconds = 135, [int]$WindowStart = 70, [int]$WindowEnd = 130, [int]$ShotAt = 100,
      [ValidateSet('G', 'R')][string]$Lot = 'R', [switch]$NoShot, [switch]$ShotOnly, [switch]$HitchOnly, [int]$HitchMs = 50, [string]$ProfileArm = '', [switch]$CaptureOnly, [int]$CaptureKicks = 36, [int]$MaxReplace = 2)
$ErrorActionPreference = 'Stop'
. F:\Crackdown\tools\machine-lock.ps1
. F:\Crackdown\scratch\ports-handler\run-slots.ps1
$wt = 'F:\Crackdown\scratch\bind-ready-crackdown\port2'
$build = Join-Path $wt 'build-ready'
$logs = Join-Path $build 'logs'
New-Item -ItemType Directory -Force $logs | Out-Null
$out = 'F:\Crackdown\scratch\bind-ready-crackdown\ab1324-' + $Set + $(if ($Set -eq 'target') { "-$Lot" })
New-Item -ItemType Directory -Force $out | Out-Null
$runsFile = Join-Path $out 'runs.txt'
$profRuns = Join-Path $out 'profile-runs.txt'
$disturbedFile = Join-Path $out 'disturbed.txt'
$procs = Join-Path $out 'procs.txt'
$log = Join-Path $out 'ab.log'
$capDir = 'F:\Crackdown\scratch\bind-ready-crackdown\captures'
function Write-Step([string]$m) { "$(Get-Date -Format s) $m" | Tee-Object -FilePath $log -Append }
$mask = if ($Lot -eq 'G') { '0x0F00' } else { '0xF000' }
$device = if ($Lot -eq 'G') { 'NVIDIA' } else { 'Radeon' }
$common = @("--game_data_root=$wt\game\assets", "--user_data_root=$build\user_data", '--crackdown_skip_intro=true',
            '--any360_gpu=true', '--any360_sys_groups=stateless,files,objects,threads,memory,xam,input,audio',
            '--any360_input_script=12:start,16:a,20:a,24:a,28:a,32:a,40:a,50:a',
            "--any360_cpu_affinity=$mask", "--any360_gpu_device=$device", '--crackdown_frame_rate=0',
            '--vsync=false', '--any360_gpu_vblank_hz=1000')
$variants = switch ($Set) {
    'getdata' { [ordered]@{ off = @('--crackdown_d3d_query_get_data=false'); on = @('--crackdown_d3d_query_get_data=true') } }
    'msaa'    { [ordered]@{ off = @('--any360_render_scale=2', '--any360_msaa_samples=1'); on = @('--any360_render_scale=2', '--any360_msaa_samples=4') } }
    'tile'    { [ordered]@{ off = @('--crackdown_single_tile_scene=false'); on = @('--crackdown_single_tile_scene=true') } }
    'target'  { [ordered]@{ off = @('--any360_render_scale=2', '--any360_msaa_samples=4', '--crackdown_single_tile_scene=false'); on = @('--any360_render_scale=2', '--any360_msaa_samples=4', '--crackdown_single_tile_scene=true') } }
}

function Invoke-Launch([string]$v, [string]$tag, [string[]]$extra, [string]$file) {
    try {
        $job = {
            $cdLogsBefore = @(Get-ChildItem $logs -Filter 'crackdown_*.log' | ForEach-Object Name)
            $a = $common + $variants[$v] + $extra
            $p = Start-Process -FilePath (Join-Path $build 'crackdown.exe') -ArgumentList $a -WorkingDirectory $build -WindowStyle Minimized -PassThru
            $t0 = Get-Date
            $prev = @{}; Get-Process | ForEach-Object { $prev[$_.Id] = $_.TotalProcessorTime.TotalSeconds }
            $next = 10
            $shotGo = $false
            while (((Get-Date) - $t0).TotalSeconds -lt $Seconds -and -not $p.HasExited) {
                Start-Sleep -Milliseconds 500
                $s = ((Get-Date) - $t0).TotalSeconds
                if ($tag -eq 'cap' -and -not $shotGo -and $s -ge $ShotAt) { $shotGo = $true; New-Item -ItemType File -Force "$capDir\crackdown_hq_tile_$v.a360cap.go" | Out-Null }
                if ($tag -eq 'prof') {
                    foreach ($mark in 70, 110) {
                        if ($s -ge $mark -and -not (Test-Path "$out\threads-$v-$mark.csv")) {
                            (Get-Process -Id $p.Id).Threads | ForEach-Object { [pscustomobject]@{ id = $_.Id; cpu_ms = $_.TotalProcessorTime.TotalMilliseconds; start = '0x{0:X}' -f [int64]$_.StartAddress } } |
                                Export-Csv -NoTypeInformation "$out\threads-$v-$mark.csv"
                        }
                    }
                }
                if ($tag -eq 'shot' -and -not $shotGo -and $s -ge $ShotAt) { $shotGo = $true; New-Item -ItemType File -Force "$out\shot-$v.png.go" | Out-Null }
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
            if ($script:disturbed -and $tag -notin 'shot', 'hitch', 'prof', 'cap') { "=== $v ($(Split-Path $kept -Leaf))" | Out-File $disturbedFile -Append -Encoding utf8 }
            else { "=== $v ($(Split-Path $kept -Leaf))" | Out-File $file -Append -Encoding utf8 }
            $skip = (Select-String -Path $kept -Pattern 'host MSAA \d, render scale|single.tile|query_get_data|GetData' | Select-Object -First 2 | ForEach-Object Line) -join ' / '
            $m = (Select-String -Path $kept -Pattern 'allowed \(mask' | Select-Object -Last 1).Line
            # Cap check: the game's own frame rate (guest frames lines) sitting at 60 or 30 in most report periods.
            $fps = @(Select-String -Path $kept -Pattern 'guest frames: ([0-9.]+) FPS' | ForEach-Object { [double]$_.Matches[0].Groups[1].Value })
            $capped = @($fps | Where-Object { [math]::Abs($_ - 60) -lt 1 -or [math]::Abs($_ - 30) -lt 0.5 }).Count
            $gpuMs = @(Select-String -Path $kept -Pattern 'GPU per frame: ([0-9.]+) ms running' | ForEach-Object { [double]$_.Matches[0].Groups[1].Value } | Select-Object -Last 6)
            $gpuAvg = if ($gpuMs.Count) { ($gpuMs | Measure-Object -Average).Average } else { 0 }
            # A launch at 60 or 30 whose GPU work fills the frame (80 % of it or more) is GPU-bound, not capped.
            $gpuBound = $fps.Count -and $gpuAvg -ge 0.8 * 1000 / $fps[-1]
            $capText = if ($fps.Count -and $capped * 2 -gt $fps.Count -and -not $gpuBound) { 'CAPPED' } elseif ($fps.Count -and $capped * 2 -gt $fps.Count) { "GPU-bound at the cap's rate (GPU $('{0:N1}' -f $gpuAvg) ms a frame), not capped" } else { 'not capped' }
            if ($capText -eq 'CAPPED') { "=== $v ($(Split-Path $kept -Leaf)) CAPPED" | Out-File (Join-Path $out 'capped.txt') -Append -Encoding utf8 }
            Write-Step "$v $tag guest FPS periods: $(($fps | ForEach-Object { '{0:N1}' -f $_ }) -join ' '); $capText"
            $cap = (Select-String -Path $kept -Pattern 'present mode' | Select-Object -First 1).Line
            Write-Step "$v $tag log=$(Split-Path $kept -Leaf) exited=$exited private=${mb}MB$(if ($script:disturbed) { ' DISTURBED' })"
            Write-Step "$v $tag skip: $skip"
            Write-Step "$v $tag mask: $(if ($m -match 'mask 0x[0-9A-Fa-f]+') { $Matches[0] } else { 'not found' }); $cap"
            if ($tag -eq 'shot') {
                Write-Step "$v shot: $(if (Test-Path "$out\shot-$v.png") { 'written' } else { 'NOT written' })"
            }
            if ($extra.Count -and $tag -notin 'shot', 'hitch', 'cap') {
                foreach ($f in 'profile.txt', 'profile.csv') {
                    $src = Join-Path $logs $f
                    if (Test-Path $src) { Move-Item -Force $src (Join-Path $out "profile-$v.$($f.Split('.')[1])") }
                    else { Write-Step "$v ${tag}: $f not written" }
                }
            }
        }
        $slotted = {
            while (-not ($slot = Enter-RunSlot -Title "crackdown ready-natives ab $v $tag")) { Start-Sleep 20 }
            try { & $job } finally { Exit-RunSlot $slot }
        }
        if ($tag -in 'shot', 'hitch', 'prof', 'cap') { Invoke-WithMachineLock -Name "crackdown ab1324 $Set $tag $v" -Lot $Lot -ScriptBlock $slotted } else { & $slotted }
    } finally { }
}

Write-Step "set $Set; exe $(Get-Item (Join-Path $build 'crackdown.exe') | ForEach-Object LastWriteTime); $Runs an arm, $Seconds s, window $WindowStart-$WindowEnd s, mask $mask, $device, lot $Lot"
if (-not $ShotOnly -and -not $HitchOnly -and -not $ProfileArm -and -not $CaptureOnly) {
# The timed series starts only once F:\Crackdown\scratch\bind-ready-crackdown\timed.go exists (the lock order the Ports
# handler sets: other sessions' checks ahead of it).
$gate = 'F:\Crackdown\scratch\bind-ready-crackdown\timed.go'
while (-not (Test-Path $gate)) { Start-Sleep 15 }
Write-Step "gate $gate found"
# Free RAM at least 10 GB before the timed series (Ports handler, 2026-12-25).
while (($free = [math]::Round((Get-CimInstance Win32_OperatingSystem).FreePhysicalMemory / 1MB, 1)) -lt 10) { Write-Step "free RAM $free GB: waiting"; Start-Sleep 30 }
Write-Step "free RAM $free GB"
# The timed series holds one -Lane AB ticket (builds suspended, lane G quiet); the screenshot launches take lane R alone.
$script:stopped = $false
Invoke-WithMachineLock -Lane AB -Name "crackdown ab1324 $Set timed series" -ScriptBlock {
    $good = @{ off = 0; on = 0 }; $replaced = @{ off = 0; on = 0 }; $n = 0
    while ($good.off -lt $Runs -or $good.on -lt $Runs) {
        foreach ($v in $variants.Keys) {
            if ($good[$v] -ge $Runs) { continue }
            $n++
            $script:disturbed = $false
            Invoke-Launch $v "$n" @() $runsFile
            if ($script:disturbed) {
                $replaced[$v]++
                Write-Step "$v launch $n DISTURBED: replacement $($replaced[$v]) of $MaxReplace"
                if ($replaced[$v] -gt $MaxReplace) { Write-Step "$v out of replacements: series stopped"; $script:stopped = $true; return }
            } else { $good[$v]++ }
        }
    }
}
if ($script:stopped) { exit 2 }
}
if ($CaptureOnly) {
    foreach ($v in $variants.Keys) {
        Invoke-Launch $v 'cap' @("--any360_gpu_capture=$capDir\crackdown_hq_tile_$v.a360cap", "--any360_gpu_capture_kicks=$CaptureKicks") $profRuns
        $c = Get-Item "$capDir\crackdown_hq_tile_$v.a360cap" -ErrorAction SilentlyContinue
        Write-Step "$v capture: $(if ($c) { '{0:N1} MB' -f ($c.Length / 1MB) } else { 'NOT written' })"
    }
} elseif ($ProfileArm) {
    Invoke-Launch $ProfileArm 'prof' @('--any360_profile_seconds=40', '--any360_profile_after=70') $profRuns
} elseif ($HitchOnly) {
    foreach ($v in $variants.Keys) {
        $hf = Join-Path $out "hitch-$v"; New-Item -ItemType Directory -Force $hf | Out-Null
        Invoke-Launch $v 'hitch' @("--any360_hitch_trace_ms=$HitchMs", "--any360_hitch_trace_folder=$hf") $profRuns
        Write-Step "$v hitch: $(@(Get-ChildItem $hf -Filter 'hitch_*.txt').Count) reports in $hf"
    }
} elseif (-not $NoShot) {
    foreach ($v in $variants.Keys) { Invoke-Launch $v 'shot' @("--any360_gpu_screenshot=$out\shot-$v.png") $profRuns }
}
Write-Step 'done'

