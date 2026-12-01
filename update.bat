@echo off
rem Commit all changes and push them to GitHub, with style.
rem Usage: update.bat ["commit message"]
rem cmd chokes on UTF-8, so this is only a launcher: the script is the PowerShell below ::PS::
set "UPD_MSG=%~1"
set "UPD_DIR=%~dp0"
powershell -NoProfile -ExecutionPolicy Bypass -Command "$s=[IO.File]::ReadAllText('%~f0',[Text.Encoding]::UTF8); iex (($s -split '\r?\n::PS::\r?\n',2)[1])"
exit /b %errorlevel%
::PS::
$ErrorActionPreference = 'Stop'
[Console]::OutputEncoding = [Text.Encoding]::UTF8
Set-Location $env:UPD_DIR
$message = if ($env:UPD_MSG) { $env:UPD_MSG } else { 'updated' }

# --- Colours (off when NO_COLOR is set) ---
$e = [char]27
$col = -not $env:NO_COLOR
function C($n) { if ($col) { "$e[38;5;${n}m" } else { '' } }
$R = if ($col) { "$e[0m" } else { '' }
$B = if ($col) { "$e[1m" } else { '' }
$D = if ($col) { "$e[2m" } else { '' }
$RED = C 203; $GRN = C 114; $YLW = C 221; $CYN = C 80; $MAG = C 177

function step($t) { Write-Host "  $MAG◆$R $B$t$R" }
function G { & git @args; if ($LASTEXITCODE -ne 0) { throw "git $($args -join ' ') failed" } }

# --- Banner ---
$lines = @(
  '██╗   ██╗ ██████╗  ██████╗   █████╗  ████████╗ ██╗ ███╗   ██╗  ██████╗',
  '██║   ██║ ██╔══██╗ ██╔══██╗ ██╔══██╗ ╚══██╔══╝ ██║ ████╗  ██║ ██╔════╝',
  '██║   ██║ ██████╔╝ ██║  ██║ ███████║    ██║    ██║ ██╔██╗ ██║ ██║  ███╗',
  '██║   ██║ ██╔═══╝  ██║  ██║ ██╔══██║    ██║    ██║ ██║╚██╗██║ ██║   ██║',
  '╚██████╔╝ ██║      ██████╔╝ ██║  ██║    ██║    ██║ ██║ ╚████║ ╚██████╔╝',
  ' ╚═════╝  ╚═╝      ╚═════╝  ╚═╝  ╚═╝    ╚═╝    ╚═╝ ╚═╝  ╚═══╝  ╚═════╝'
)
$grad = 51, 45, 39, 33, 63, 99
Write-Host
for ($i = 0; $i -lt 6; $i++) {
  Write-Host "  $(C $grad[$i])$($lines[$i])$R" -NoNewline:($i -eq 4)
  if ($i -eq 4) {
    # the three dots pop in one after another
    Write-Host '  ' -NoNewline
    foreach ($c in 51, 45, 39) {
      Write-Host "$B$e[38;5;231m✸$R" -NoNewline; Start-Sleep -Milliseconds 70
      Write-Host "$e[1D$B$(C $c)▄$R " -NoNewline; Start-Sleep -Milliseconds 70
    }
    Write-Host
  }
}
Write-Host
Write-Host "  $D$(git rev-parse --abbrev-ref HEAD)  ·  $(Get-Date -Format 'ddd dd MMM, HH:mm')$R"
Write-Host

$code = 0
try {
  # --- 1. Stage ---
  step 'Staging changes'
  G add -A
  $committed = $false
  $files = git diff --cached --name-status --no-renames
  if ($files) {
    foreach ($l in $files) {
      $st, $f = $l -split "`t", 2
      switch ($st) {
        'A' { Write-Host "    $GRN+$R $f" }
        'M' { Write-Host "    $YLW~$R $f" }
        'D' { Write-Host "    $RED−$R $D$f$R" }
        default { Write-Host "    $D?$R $f" }
      }
    }
    $stats = (git diff --cached --shortstat).Trim()

    # --- 2. Commit ---
    Write-Host
    step 'Committing'
    G commit --quiet -m $message
    Write-Host "    $GRN✔$R $(git log -1 --format=%h) $D“$message”$R"
    Write-Host "    $D$stats$R"
    $committed = $true
  } else {
    Write-Host "    ${D}nothing new to commit$R"
  }

  # --- 3. Sync ---
  Write-Host
  step 'Syncing with GitHub'
  G pull --rebase --quiet
  Write-Host "    $GRN✔$R up to date with remote"

  # --- 4. Push ---
  Write-Host
  step 'Pushing'
  # '@{u}' loses its braces in PowerShell 5.1, so ask for the upstream name instead
  $up = git for-each-ref --format='%(upstream:short)' "refs/heads/$(git rev-parse --abbrev-ref HEAD)"
  $ahead = if ($up) { [int](git rev-list --count "$up..HEAD") } else { 1 }  # no upstream yet: push sets it up
  if ($ahead -eq 0) {
    Write-Host "    ${D}nothing to push$R"
  } else {
    G push --quiet
    Write-Host "    $GRN✔$R $ahead commit(s) pushed"
  }

  # --- Done ---
  $url = (git remote get-url origin) -replace '^git@([^:]+):', 'https://$1/' -replace '\.git$', ''
  Write-Host
  if ($committed -or $ahead -gt 0) {
    Write-Host "  $GRN$B✨ All done!$R  $CYN$url/commit/$(git rev-parse --short HEAD)$R"
  } else {
    Write-Host "  $GRN$B✨ Already up to date.$R  $CYN$url$R"
  }
} catch {
  Write-Host "`n  $RED$B✘ Something went wrong$R ($($_.Exception.Message)). Stopped at the step above."
  $code = 1
}

# --- Wait for Enter, with the key pulsing like the dots ---
Write-Host
if (-not [Console]::IsInputRedirected) {
  $heat = 51, 45, 39, 33, 63, 99, 63, 33, 39, 45
  $f = 0
  [Console]::CursorVisible = $false
  do {
    while (-not [Console]::KeyAvailable) {
      Write-Host "`r  ${D}Press$R $e[1;7;38;5;$($heat[$f % 10])m ⏎ ENTER $R ${D}to close$R" -NoNewline
      Start-Sleep -Milliseconds 90; $f++
    }
  } while ([Console]::ReadKey($true).Key -ne 'Enter')
  [Console]::CursorVisible = $true
  Write-Host
}
exit $code
