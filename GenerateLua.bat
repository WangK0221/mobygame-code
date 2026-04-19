@echo off
setlocal

set "PROJECT_DIR=%~dp0"
set "ENGINE_DIR=D:\Epic Games\UnrealEngine-5.1"
set "LUA_TOOL=%PROJECT_DIR%Plugins\SUG_ProjectTool\LuaReflect\Binaries\Win64\GenerateLuaProgram.exe"

if exist "%LUA_TOOL%" (
    "%LUA_TOOL%" ProjectPath="%PROJECT_DIR%"
) else (
    echo [Skip] Missing Lua generator: %LUA_TOOL%
)

call "%ENGINE_DIR%\Engine\Build\BatchFiles\GenerateProjectFiles.bat" -project="%PROJECT_DIR%MobyGame.uproject" -game -engine
