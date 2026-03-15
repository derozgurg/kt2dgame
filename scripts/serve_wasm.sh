#!/usr/bin/env bash
set -euo pipefail

# serve_wasm.sh
# WASM build çıktılarını serve eder.
# Kullanım:
#   ./serve_wasm.sh
#   ./serve_wasm.sh --port 9000
#   ./serve_wasm.sh --no-open
#   ./serve_wasm.sh --no-build

PORT=8000
OPEN_BROWSER=1
DO_BUILD=1

ROOT_DIR="$(cd "$(dirname "$0")" && pwd)"
BUILD_DIR="$ROOT_DIR/cmake-build-debug"
WASM_DIR="$BUILD_DIR"

usage() {
  cat <<USAGE
Usage: $0 [--port N] [--no-open] [--no-build]

Options:
  --port N        Serve on port N (default: 8000)
  --no-open       Don't open browser automatically
  --no-build      Don't run cmake build before serving
  --help          Show help
USAGE
  exit 1
}

while [[ $# -gt 0 ]]; do
  case "$1" in
    --port|-p)
      PORT="$2"
      shift 2
      ;;
    --no-open)
      OPEN_BROWSER=0
      shift
      ;;
    --no-build)
      DO_BUILD=0
      shift
      ;;
    --help|-h)
      usage
      ;;
    *)
      echo "Unknown option: $1"
      usage
      ;;
  esac
done

# build wasm (if requested)
if [ "$DO_BUILD" -eq 1 ]; then
  echo "Building WASM..."
  cmake -S . -B "$BUILD_DIR"
  cmake --build "$BUILD_DIR"
fi

# check wasm output
if [ ! -f "$BUILD_DIR/game.html" ]; then
  echo "Error: $BUILD_DIR/game.html not found. Build failed?" >&2
  exit 2
fi

URL="http://localhost:$PORT/game.html"

# serve
if command -v emrun >/dev/null 2>&1; then
  echo "Serving with emrun on port $PORT"
  if [ "$OPEN_BROWSER" -eq 1 ]; then
    emrun --port "$PORT" "$BUILD_DIR/game.html"
  else
    emrun --no_browser --port "$PORT" "$BUILD_DIR/game.html"
  fi
else
  echo "emrun not found; using python http.server"
  if [ "$OPEN_BROWSER" -eq 1 ]; then
    python3 -m http.server "$PORT" --directory "$BUILD_DIR" &
    PID=$!
    sleep 0.4
    if command -v open >/dev/null 2>&1; then
      open "$URL" || true
    elif command -v xdg-open >/dev/null 2>&1; then
      xdg-open "$URL" || true
    else
      echo "Open browser: $URL"
    fi
    wait $PID
  else
    python3 -m http.server "$PORT" --directory "$BUILD_DIR"
  fi
fi