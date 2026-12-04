@echo off
cd /d "%~dp0"
powershell -NoProfile -Command "$url='http://127.0.0.1:8787'; function Ready { try { $r=Invoke-RestMethod ($url+'/api/students') -TimeoutSec 2; return $null -ne $r.summary.count } catch { return $false } }; if (!(Ready)) { $p=Start-Process -FilePath '.\dashboard.exe' -WorkingDirectory (Get-Location).Path -WindowStyle Hidden -PassThru; for ($i=0;$i -lt 40;$i++) { if (Ready) {break}; if ($p.HasExited) {break}; Start-Sleep -Milliseconds 150 } }; if (!(Ready)) { Write-Host 'Startup failed. Check port 8787 and students.json. Run dashboard.exe in a terminal for details.'; exit 1 }; Start-Process $url"
if errorlevel 1 pause
