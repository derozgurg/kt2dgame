@echo off
REM Minimal gradlew.bat shim - prefers system gradle, otherwise prints instructions.
where gradle >nul 2>nul
IF %ERRORLEVEL%==0 (
  gradle %*
) ELSE (
  echo ****************************************************************
  echo Gradle not found. Install Android Studio or Gradle and run gradlew.bat assembleDebug
  echo ****************************************************************
  exit /B 0
)

