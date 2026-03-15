#!/usr/bin/env bash
set -euo pipefail

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
REPO_ROOT="$(cd "${SCRIPT_DIR}/../.." && pwd)"

# If em++ is not available, try to source the emsdk env from the repo's external/emsdk
if ! command -v em++ >/dev/null 2>&1; then
  if [ -f "${REPO_ROOT}/external/emsdk/emsdk_env.sh" ]; then
    echo "em++ not found; sourcing ${REPO_ROOT}/external/emsdk/emsdk_env.sh"
    # shellcheck disable=SC1090
    source "${REPO_ROOT}/external/emsdk/emsdk_env.sh"
  fi
fi

if ! command -v em++ >/dev/null 2>&1; then
  echo "Error: em++ not found. Source emsdk_env.sh first."
  exit 1
fi

# Repository root is two levels up from target/web
ROOT_DIR="${REPO_ROOT}"
OUT_DIR="${ROOT_DIR}/target/web"

mkdir -p "${OUT_DIR}"

SRCS=(
  "${ROOT_DIR}/engine/src/App.cpp"
  "${ROOT_DIR}/engine/src/display/Line.cpp"
  "${ROOT_DIR}/engine/src/display/Stage.cpp"
  "${ROOT_DIR}/engine/src/display/Container.cpp"
  "${ROOT_DIR}/game/src/main.cpp"
  "${ROOT_DIR}/game/src/game/Game.cpp"
)

echo "Building WebAssembly with em++ (output: ${OUT_DIR}/game.html)..."

em++ "${SRCS[@]}" \
    -std=c++20 -O3 \
    -sUSE_SDL=2 \
    -sALLOW_MEMORY_GROWTH=1 \
    -sASSERTIONS=1 \
    -I"${ROOT_DIR}/engine/include" \
    -I"${ROOT_DIR}/game/src" \
    -o "${OUT_DIR}/game.html"

echo "WASM build complete: ${OUT_DIR}/game.html"