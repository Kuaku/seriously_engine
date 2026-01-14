@echo off
setlocal enabledelayedexpansion

echo ===================================
echo Building game...
echo ===================================
echo.

if not exist build mkdir build

echo Finding source files...
set "sources="

REM Find .cpp files in src root
for %%f in (src\*.cpp) do (
    set "sources=!sources! %%f"
)

REM Find .cpp files in engine subdirectories
for %%f in (src\engine\core\*.cpp) do (
    set "sources=!sources! %%f"
)
for %%f in (src\engine\ecs\*.cpp) do (
    set "sources=!sources! %%f"
)
for %%f in (src\engine\components\*.cpp) do (
    set "sources=!sources! %%f"
)
for %%f in (src\engine\systems\*.cpp) do (
    set "sources=!sources! %%f"
)
for %%f in (src\engine\renderer\*.cpp) do (
    set "sources=!sources! %%f"
)
for %%f in (src\engine\utils\*.cpp) do (
    set "sources=!sources! %%f"
)

if "!sources!"=="" (
    echo ERROR: No .cpp files found!
    exit /b 1
)

echo Found:!sources!
echo.
echo Compiling with Emscripten...
emcc!sources! -o build\game.js -s USE_SDL=2 -s WASM=1 -s ALLOW_MEMORY_GROWTH=1 -s NO_DISABLE_EXCEPTION_CATCHING -Isrc -Isrc\engine

if %errorlevel% neq 0 (
    echo.
    echo ===================================
    echo Build FAILED!
    echo ===================================
    exit /b 1
)

echo.
echo Copying HTML file...
if exist src\index.html (
    copy /Y src\index.html build\index.html >nul
    echo Copied: src\index.html
) else if exist index.html (
    copy /Y index.html build\index.html >nul
    echo Copied: index.html
) else (
    echo WARNING: index.html not found!
)

echo.
echo ===================================
echo Build SUCCESS!
echo Output: build\game.js
echo ===================================
