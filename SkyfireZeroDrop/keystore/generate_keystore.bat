@echo off
REM ================================================================
REM Skyfire: Zerodrop — Android Release Keystore Generator
REM ================================================================
REM Run this ONCE to create the release signing key.
REM BACKUP THE RESULTING .jks FILE SECURELY (offline + cloud)!
REM LOSING IT MEANS PERMANENT INABILITY TO UPDATE ON GOOGLE PLAY.
REM ================================================================

set KEYSTORE_PATH=skyfire-release.jks
set ALIAS=skyfire
set VALIDITY=9125  REM 25 years
set KEY_ALG=RSA
set KEY_SIZE=2048
set SIG_ALG=SHA256withRSA

echo.
echo ╔══════════════════════════════════════════════════════════════╗
echo ║  Skyfire: Zerodrop — Release Keystore Generator            ║
echo ║  This creates the signing key for Google Play uploads.     ║
echo ╚══════════════════════════════════════════════════════════════╝
echo.

if exist "%KEYSTORE_PATH%" (
    echo [WARN] Keystore already exists: %KEYSTORE_PATH%
    echo Do you want to overwrite? (y/N)
    set /p ANSWER=
    if /i not "%ANSWER%"=="y" (
        echo Aborted.
        pause
        exit /b 1
    )
)

echo.
echo Enter keystore password (storepass):
set /p STOREPASS=
if "%STOREPASS%"=="" (
    echo Password cannot be empty.
    pause
    exit /b 1
)

echo.
echo Enter key password (keypass) [same as storepass]:
set /p KEYPASS=
if "%KEYPASS%"=="" set KEYPASS=%STOREPASS%

echo.
echo Distinguished Name (DN) details:
echo CN=Skyfire Studios, OU=Skyfire: Zerodrop, O=Skyfire Studios, L=City, ST=State, C=US
echo (Press Enter to accept defaults, or type custom values)
set /p DN_CN=CN [Skyfire Studios]:
set /p DN_OU=OU [Skyfire: Zerodrop]:
set /p DN_O=O [Skyfire Studios]:
set /p DN_L=L [City]:
set /p DN_ST=ST [State]:
set /p DN_C=C [US]:

if "%DN_CN%"=="" set DN_CN=Skyfire Studios
if "%DN_OU%"=="" set DN_OU=Skyfire: Zerodrop
if "%DN_O%"=="" set DN_O=Skyfire Studios
if "%DN_L%"=="" set DN_L=City
if "%DN_ST%"=="" set DN_ST=State
if "%DN_C%"=="" set DN_C=US

set DN="CN=%DN_CN%, OU=%DN_OU%, O=%DN_O%, L=%DN_L%, ST=%DN_ST%, C=%DN_C%"

echo.
echo Generating keystore...
echo keystore: %KEYSTORE_PATH%
echo alias:    %ALIAS%
echo validity: %VALIDITY% days
echo DN:       %DN%
echo.

keytool -genkeypair ^
    -alias %ALIAS% ^
    -keyalg %KEY_ALG% ^
    -keysize %KEY_SIZE% ^
    -sigalg %SIG_ALG% ^
    -keystore %KEYSTORE_PATH% ^
    -storepass %STOREPASS% ^
    -keypass %KEYPASS% ^
    -dname %DN% ^
    -validity %VALIDITY% ^
    -storetype JKS

if errorlevel 1 (
    echo.
    echo [ERROR] keytool failed. Check Java JDK installation and PATH.
    pause
    exit /b 1
)

echo.
echo ═══════════════════════════════════════════════════════════════
echo [SUCCESS] Keystore created: %KEYSTORE_PATH%
echo.
echo ╔══════════════════════════════════════════════════════════════╗
echo ║  CRITICAL: BACKUP THIS FILE NOW!                            ║
echo ║                                                             ║
echo ║  1. Copy %KEYSTORE_PATH% to:                               ║
echo ║     - Encrypted USB drive (offline)                        ║
echo ║     - Encrypted cloud storage (e.g., 1Password, Bitwarden) ║
echo ║     - Print QR code of password + store in safe            ║
echo ║                                                             ║
echo ║  2. Record these credentials securely:                     ║
echo ║     Keystore password: %STOREPASS%                          ║
echo ║     Key password:      %KEYPASS%                            ║
echo ║     Alias:               %ALIAS%                            ║
echo ║                                                             ║
echo ║  3. Add to Git secrets for CI/CD (NEVER commit .jks)       ║
echo ║                                                             ║
echo ║  LOSING THIS FILE = PERMANENT LOSS OF PLAY STORE UPDATES   ║
echo ╚═════════════════════════════════════════════════════════════╝
echo.

echo Verification:
keytool -list -v -keystore %KEYSTORE_PATH% -storepass %STOREPASS% -alias %ALIAS%

echo.
echo Done. Press any key to exit.
pause