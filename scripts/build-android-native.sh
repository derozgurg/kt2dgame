#!/usr/bin/env bash
set -euo pipefail

# Build native Android libraries (libmain.so, libengine.so, SDL2) using the Android NDK
# and CMake. This produces per-ABI .so files under target/android/app/src/main/jniLibs/<ABI>/

# Usage: ./scripts/build-android-native.sh [--ndk /path/to/ndk] [--platform android-21] [--abis "armeabi-v7a arm64-v8a"]

SCRIPT_DIR=$(cd "$(dirname "$0")" && pwd)
REPO_ROOT="$(cd "$SCRIPT_DIR/.." && pwd)"
APP_CPP_DIR="$REPO_ROOT/target/android/app/src/main/cpp"
OUT_JNILIBS_DIR="$REPO_ROOT/target/android/app/src/main/jniLibs"

# Defaults
NDK=${ANDROID_NDK_HOME:-${ANDROID_NDK_ROOT:-${NDK:-}}}
ANDROID_PLATFORM="android-21"
ABIS=("armeabi-v7a" "arm64-v8a")
BUILD_TYPE=Release

# Parse args
while [[ $# -gt 0 ]]; do
  case "$1" in
    --ndk) NDK="$2"; shift 2;;
    --platform) ANDROID_PLATFORM="$2"; shift 2;;
    --abis) IFS=',' read -r -a ABIS <<<"$2"; shift 2;;
    --debug) BUILD_TYPE=Debug; shift;;
    -h|--help) echo "Usage: $0 [--ndk /path/to/ndk] [--platform android-21] [--abis \"armeabi-v7a,arm64-v8a\"] [--debug]"; exit 0;;
    *) echo "Unknown arg: $1"; exit 1;;
  esac
done

if [[ -z "$NDK" ]]; then
  echo "ERROR: Android NDK not found. Set ANDROID_NDK_HOME or pass --ndk /path/to/ndk"
  exit 1
fi

echo "Using NDK: $NDK"

# Ensure jniLibs dir exists
mkdir -p "$OUT_JNILIBS_DIR"

for ABI in "${ABIS[@]}"; do
  echo "\nBuilding ABI: $ABI"
  BUILD_DIR="$REPO_ROOT/build-android-$ABI"
  rm -rf "$BUILD_DIR"
  mkdir -p "$BUILD_DIR"

  cmake -S "$APP_CPP_DIR" -B "$BUILD_DIR" \
    -DCMAKE_BUILD_TYPE=$BUILD_TYPE \
    -DCMAKE_TOOLCHAIN_FILE="$NDK/build/cmake/android.toolchain.cmake" \
    -DANDROID_ABI="$ABI" \
    -DANDROID_PLATFORM="$ANDROID_PLATFORM" \
    -DANDROID_STL=c++_static \
    -DANDROID_CPP_FEATURES="exceptions rtti" \
    -G "Unix Makefiles"

  cmake --build "$BUILD_DIR" --config $BUILD_TYPE --target main -j $(nproc || echo 4)

  # Copy produced .so files into jniLibs
  ABI_OUT_DIR="$OUT_JNILIBS_DIR/$ABI"
  mkdir -p "$ABI_OUT_DIR"

  # Find all .so files in build dir and copy
  find "$BUILD_DIR" -name "*.so" -type f -print0 | xargs -0 -I{} cp {} "$ABI_OUT_DIR/" || true

  echo "ABI $ABI build completed. Libraries copied to $ABI_OUT_DIR"
done

echo "\nAll done. Next steps:"
echo "  1) Open target/android in Android Studio or run: cd target/android && ./gradlew assembleDebug"
echo "  2) If you don't have a real gradle wrapper, install Gradle or generate it locally with 'gradle wrapper' in target/android"

exit 0

