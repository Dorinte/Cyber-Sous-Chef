@echo off
rem Configure, build, and deploy the Qt application with CMake.
setlocal EnableExtensions

for %%I in ("%~dp0..") do set "ROOT=%%~fI"
set "BUILD=%ROOT%\build\qt-ui"
set "CONFIG=Release"
set "RUN=0"
set "CLEAN=0"

:args
if "%~1"=="" goto args_done
if /i "%~1"=="--run" (
    set "RUN=1"
) else if /i "%~1"=="--clean" (
    set "CLEAN=1"
) else if /i "%~1"=="--debug" (
    set "CONFIG=Debug"
) else if /i "%~1"=="--help" (
    goto usage
) else if /i "%~1"=="-h" (
    goto usage
) else (
    echo build_win: unknown option: %~1 1>&2
    exit /b 2
)
shift
goto args

:args_done
set "APPDIR=%BUILD%\app\%CONFIG%"
set "OUT=%APPDIR%\bin\CyberSousChef.exe"

if %CLEAN%==1 (
    if exist "%BUILD%\CMakeCache.txt" (
        cmake --build "%BUILD%" --config %CONFIG% --target clean || exit /b 1
    )
    if exist "%APPDIR%" (
        rmdir /s /q "%APPDIR%" || exit /b 1
    )
    exit /b 0
)

rem Respect an explicit Qt installation or CMake search path before looking in C:\Qt.
if not defined QT_ROOT if defined QTDIR set "QT_ROOT=%QTDIR%"
if not defined QT_ROOT if not defined CMAKE_PREFIX_PATH (
    for /d %%V in ("C:\Qt\*") do (
        if exist "%%~fV\msvc2022_64\lib\cmake\Qt6\Qt6Config.cmake" set "QT_ROOT=%%~fV\msvc2022_64"
    )
)

if defined QT_ROOT (
    cmake -S "%ROOT%" -B "%BUILD%" -DCMAKE_BUILD_TYPE=%CONFIG% "-DCMAKE_PREFIX_PATH=%QT_ROOT%" || exit /b 1
) else (
    cmake -S "%ROOT%" -B "%BUILD%" -DCMAKE_BUILD_TYPE=%CONFIG% || exit /b 1
)
cmake --build "%BUILD%" --config %CONFIG% --parallel || exit /b 1
cmake --install "%BUILD%" --config %CONFIG% --prefix "%APPDIR%" || exit /b 1

if %RUN%==1 (
    echo --- run ---
    "%OUT%"
    exit /b
)
echo Application: %OUT%
exit /b 0

:usage
echo Build and deploy the Qt application with CMake.
echo.
echo Usage:
echo   scripts\build_win.bat            Release build
echo   scripts\build_win.bat --run      build and launch
echo   scripts\build_win.bat --debug    Debug build ^(combine with --run^)
echo   scripts\build_win.bat --clean    clean the selected configuration and deployed app
echo   scripts\build_win.bat --help
echo.
echo Output: build\qt-ui\app\Release\bin\CyberSousChef.exe ^(or Debug^)
echo Set QT_ROOT to a Qt kit directory, or use CMAKE_PREFIX_PATH.
echo Qt kits under C:\Qt are detected automatically.
exit /b 0
