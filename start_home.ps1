# Smart Home - Production Launch Script
# Uses SSH Key tunneling for persistence

Write-Host "--- INITIALIZING PRODUCTION SMART HOME ---" -ForegroundColor Cyan

# 0. Clean up any old zombie processes
Write-Host "Cleaning up old processes..." -ForegroundColor Gray
Stop-Process -Name python -Force -ErrorAction SilentlyContinue 
Stop-Process -Name node -Force -ErrorAction SilentlyContinue
Stop-Process -Name ssh -Force -ErrorAction SilentlyContinue
Start-Sleep -Seconds 1

# 1. Start Python Backend
Write-Host "Starting FastAPI Backend..." -ForegroundColor Yellow
Start-Process powershell -ArgumentList "-NoExit", "-Command", "cd $PWD; .\backend\.venv\Scripts\python.exe backend\main.py"

# 2. Start SSH Tunnel (Pinggy)
Write-Host "Establishing Secure SSH Tunnel (Pinggy)..." -ForegroundColor Yellow
$sshTunnel = Start-Process powershell -PassThru -ArgumentList "-NoExit", "-Command", "ssh -p 443 -o StrictHostKeyChecking=no -R0:localhost:8000 p.pinggy.io"

Write-Host "`n" + "="*70 -ForegroundColor Cyan
Write-Host "🏠 PRODUCTION HUB IS NOW ONLINE" -ForegroundColor Green
Write-Host "======================================================================" -ForegroundColor Cyan
Write-Host "Check the new SSH window for your PUBLIC URL." -ForegroundColor White
Write-Host "Take that URL and add it to your VERCEL 'VITE_BACKEND_URL' setting." -ForegroundColor Yellow
Write-Host "======================================================================" -ForegroundColor Cyan
Write-Host ""
Write-Host "KEEP THESE WINDOWS OPEN TO STAY ONLINE."

# Keep the script alive
while($true) { Start-Sleep -Seconds 60 }
