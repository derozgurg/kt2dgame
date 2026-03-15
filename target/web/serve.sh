#!/usr/bin/env bash
set -euo pipefail

# serve.sh - lightweight local server for the built web output
# Usage: ./serve.sh [port]
# Default port: 8000

PORT="${1:-8000}"
# directory where this script lives (target/web)
DIR="$(cd "$(dirname "$0")" && pwd)"
WEBROOT="$DIR"

echo "Serving web folder: $WEBROOT on http://localhost:${PORT}/"

# Use Python3 with a small wrapper to ensure .wasm gets the correct MIME type
if command -v python3 >/dev/null 2>&1; then
    echo "Using python3 http.server with proper .wasm MIME type"
    python3 - <<PYTHON
import http.server
import socketserver
import mimetypes
import os

PORT = ${PORT}
WEBROOT = r"${WEBROOT}"

# Ensure .wasm has correct MIME
mimetypes.add_type('application/wasm', '.wasm')

class Handler(http.server.SimpleHTTPRequestHandler):
    def __init__(self, *args, **kwargs):
        super().__init__(*args, directory=WEBROOT, **kwargs)

if __name__ == '__main__':
    with socketserver.TCPServer(("", PORT), Handler) as httpd:
        print(f"Serving at http://localhost:{PORT}")
        # Try to open browser on macOS
        try:
            import webbrowser
            webbrowser.open(f'http://localhost:{PORT}/game.html')
        except Exception:
            pass
        httpd.serve_forever()
PYTHON
    exit 0
fi

# Fallbacks: python (maybe 2) or busybox
if command -v python >/dev/null 2>&1; then
    PY_VER=$(python -c 'import sys; print(sys.version_info[0])' 2>/dev/null || true)
    if [[ "$PY_VER" == "3" ]]; then
        echo "Using python (3) http.server"
        exec python -m http.server "$PORT" --directory "$WEBROOT"
    elif [[ "$PY_VER" == "2" ]]; then
        echo "Using python 2 SimpleHTTPServer (no .wasm MIME fix)"
        exec python -m SimpleHTTPServer "$PORT"
    fi
fi

if command -v busybox >/dev/null 2>&1; then
    echo "Using busybox httpd"
    exec busybox httpd -f -p "$PORT" -h "$WEBROOT"
fi

echo "No suitable HTTP server found (install python3)." >&2
exit 1
