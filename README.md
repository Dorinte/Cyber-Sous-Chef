# Cyber Sous Chef

## Releases

GitHub Actions builds each branch push. A successful push to `main` publishes all three archives together on the [Releases page](https://github.com/waffle22562256/CyberSousChef/releases). Extract the whole archive so the Qt libraries stay with the app.

- Windows (x64): run `bin/CyberSousChef.exe`.
- macOS (Apple silicon): open `CyberSousChef.app`.
- Linux (x64, built on Ubuntu 24.04): run `bin/CyberSousChef`.

## Building

### VS Code (Windows and macOS)

- **Build:** `Ctrl+Shift+B` (`Cmd+Shift+B` on macOS) runs the `build operation` task.
- **Run / clean:** `Terminal > Run Task...` → `run operation` or `clean operation`.
- **Debug:** `F5` and pick the Windows (MSVC) or macOS (LLDB) configuration. It builds an unoptimized copy into `build/debug/` first.
- **Build:** `Ctrl+Shift+B` (`Cmd+Shift+B` on macOS) runs the default `build Qt UI` task.
- **Run / clean:** `Terminal > Run Task...` → `run Qt UI` or `clean Qt UI`.
- **Debug:** `F5` and pick `Debug Qt UI (Windows, MSVC)` or `Debug Qt UI (macOS, LLDB)`. The `debug build Qt UI` task builds and deploys the Debug application first.

### Windows

```bat
scripts\build_win.bat           :: compile
scripts\build_win.bat --run     :: compile and run
scripts\build_win.bat --debug   :: unoptimized build with debug info into build\debug\
scripts\build_win.bat --clean   :: remove build output
```

### macOS

```sh
scripts/build_operation.sh           # compile
scripts/build_operation.sh --run     # compile and run
scripts/build_operation.sh --debug   # unoptimized build with debug info into build/debug/
scripts/build_operation.sh --clean   # remove the binary
```
