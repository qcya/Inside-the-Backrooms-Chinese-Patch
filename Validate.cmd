@echo off
rem Created by ChatGPT (Codex) | Inside the Backrooms Chinese patch
setlocal DisableDelayedExpansion
if "%~1"=="" (
  "%SystemRoot%\System32\WindowsPowerShell\v1.0\powershell.exe" -NoLogo -NoProfile -ExecutionPolicy Bypass -File "%~dp0Patch.ps1" -Action Validate
) else (
  "%SystemRoot%\System32\WindowsPowerShell\v1.0\powershell.exe" -NoLogo -NoProfile -ExecutionPolicy Bypass -File "%~dp0Patch.ps1" -Action Validate -GameDir "%~f1"
)
set "rc=%ERRORLEVEL%"
if not defined ITB_NO_PAUSE pause
exit /b %rc%
