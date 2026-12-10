@echo off
echo ====================================================
echo UltimateEngine Compiler Script
echo ====================================================
echo.

set "NDK_PATH=C:\Users\Darsh\AppData\Local\Android\Sdk\ndk\24.0.8215888"

if not exist "%NDK_PATH%" (
    echo [ERROR] Android NDK not found at %NDK_PATH%
    pause
    exit /b 1
)

echo Using NDK: %NDK_PATH%
echo Compiling source code...
echo.

call "%NDK_PATH%\ndk-build.cmd" -C "app\src\main\jni" ^
    NDK_PROJECT_PATH="app\src\main" ^
    NDK_LIBS_OUT="app\src\main\libs" ^
    NDK_OUT="app\src\main\obj" ^
    -j2

if %ERRORLEVEL% NEQ 0 (
    echo.
    echo [ERROR] Compilation failed!
    pause
    exit /b %ERRORLEVEL%
)

echo.
echo Copying libsoimod.so to project root...
copy "app\src\main\libs\arm64-v8a\libsoimod.so" "libsoimod.so" /Y

echo.
echo ====================================================
echo Build Successful! libsoimod.so is ready in root folder.
echo ====================================================
echo.
pause
