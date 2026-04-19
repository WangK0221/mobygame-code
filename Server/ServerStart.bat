@echo off
setlocal

set "SCRIPT_DIR=%~dp0"

start "" "%SCRIPT_DIR%dbServer.bat"
timeout /t 1 /nobreak >nul
start "" "%SCRIPT_DIR%CenterServer.bat"
timeout /t 1 /nobreak >nul
start "" "%SCRIPT_DIR%GateServer.bat"
timeout /t 1 /nobreak >nul
start "" "%SCRIPT_DIR%LoginServer.bat"
timeout /t 1 /nobreak >nul
start "" "%SCRIPT_DIR%MobaDSGuardGatewayServer.bat"
