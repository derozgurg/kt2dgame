#!/usr/bin/env bash
set -euo pipefail

# Setup Emscripten SDK (emsdk) under third_party/emsdk
# Run this script from the repo root or call it directly. It will clone emsdk into third_party/emsdk,
# install and activate the 'latest' SDK, and print the command to source the env.

REPO_ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
EMSDK_DIR="${REPO_ROOT}/third_party/emsdk"

if [ -d "${EMSDK_DIR}" ]; then
  echo "emsdk directory already exists at ${EMSDK_DIR}."
  echo "If you want a fresh install, remove it and re-run this script."
else
  echo "Cloning emsdk into ${EMSDK_DIR}..."
  git clone https://github.com/emscripten-core/emsdk.git "${EMSDK_DIR}"
fi

cd "${EMSDK_DIR}"

echo "Installing and activating latest emsdk... (this may take a while)"
./emsdk install latest
./emsdk activate latest

echo "
Emscripten installed in: ${EMSDK_DIR}
To use em++ in your current shell, run:

  source ${EMSDK_DIR}/emsdk_env.sh

Or add that line to your shell startup file.
"
