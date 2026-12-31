#!/bin/sh
# Configure, build, and deploy the Qt application with CMake.
set -eu

usage() {
    cat <<'EOF'
Build and deploy the Qt application with CMake.

Usage:
  scripts/build_operation.sh            Release build
  scripts/build_operation.sh --run      build and launch
  scripts/build_operation.sh --debug    Debug build (combine with --run)
  scripts/build_operation.sh --clean    clean the selected configuration and deployed app
  scripts/build_operation.sh --help

Output: build/qt-ui/app/Release/bin/CyberSousChef (or Debug)
On macOS: build/qt-ui/app/Release/CyberSousChef.app (or Debug)
Set QT_ROOT to a Qt kit directory, or use CMAKE_PREFIX_PATH.
On Windows, this script delegates to build_win.bat.
EOF
}

ROOT=$(CDPATH= cd -- "$(dirname -- "$0")/.." && pwd)
BUILD=$ROOT/build/qt-ui
CONFIG=Release
run=0
clean=0
for arg in "$@"; do
    case $arg in
        --run) run=1 ;;
        --clean) clean=1 ;;
        --debug) CONFIG=Debug ;;
        -h | --help) usage; exit 0 ;;
        *)
            printf 'build_operation: unknown option: %s\n' "$arg" >&2
            usage >&2
            exit 2
            ;;
    esac
done

platform=$(uname -s)
case $platform in
    MINGW* | MSYS* | CYGWIN*)
        exec "$ROOT/scripts/build_win.bat" "$@"
        ;;
esac

APPDIR=$BUILD/app/$CONFIG
if [ "$clean" -eq 1 ]; then
    if [ -f "$BUILD/CMakeCache.txt" ]; then
        cmake --build "$BUILD" --config "$CONFIG" --target clean
    fi
    rm -rf "$APPDIR"
    exit 0
fi

QT_ROOT=${QT_ROOT:-${QTDIR:-}}
if [ -n "$QT_ROOT" ]; then
    cmake -S "$ROOT" -B "$BUILD" "-DCMAKE_BUILD_TYPE=$CONFIG" "-DCMAKE_PREFIX_PATH=$QT_ROOT"
else
    cmake -S "$ROOT" -B "$BUILD" "-DCMAKE_BUILD_TYPE=$CONFIG"
fi
cmake --build "$BUILD" --config "$CONFIG" --parallel
cmake --install "$BUILD" --config "$CONFIG" --prefix "$APPDIR"

case $platform in
    Darwin) OUT=$APPDIR/CyberSousChef.app/Contents/MacOS/CyberSousChef ;;
    *) OUT=$APPDIR/bin/CyberSousChef ;;
esac

if [ "$run" -eq 1 ]; then
    printf '%s\n' '--- run ---'
    exec "$OUT"
fi
printf 'Application: %s\n' "$OUT"
