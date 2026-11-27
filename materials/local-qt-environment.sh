# Source this from the VS Code integrated terminal when using the locally prepared dependencies.
WORKSHOP_RUNTIME="${1:-/Users/workada/Documents/Codex/2026-11-20/ban/work/four-classic-workshops/runtime}"
QT5="$WORKSHOP_RUNTIME/brewprefix/opt/qt@5"
SQLITE3="$WORKSHOP_RUNTIME/brewprefix/opt/sqlite"
if [[ ! -x "$QT5/bin/lrelease" || ! -f "$SQLITE3/include/sqlite3.h" ]]; then
  printf 'Local Qt runtime was not found. Set QT5 and SQLITE3 to your installed paths.\n' >&2
  return 1
fi
export PATH="$WORKSHOP_RUNTIME/../linkding/.venv/bin:$WORKSHOP_RUNTIME/brewprefix/bin:$PATH"
export DYLD_FRAMEWORK_PATH="$QT5/lib"
export DYLD_LIBRARY_PATH="$WORKSHOP_RUNTIME/brewprefix/lib"
export QT_PLUGIN_PATH="$QT5/plugins"
export QT5 SQLITE3 WORKSHOP_RUNTIME
