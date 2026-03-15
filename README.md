# cgrapchstd2 — SDL2 FetchContent (static) setup

This project has been updated to fetch SDL2 as a static subproject using CMake's `FetchContent`.

What I changed
- `CMakeLists.txt`: added `FetchContent` to download SDL2 from the official repo and set `BUILD_SHARED_LIBS OFF` so the SDL2 subproject is built as static by default. The CMake file links the `SDL2::SDL2` target to the `cgrapchstd2` executable when available. Fallback to system `pkg-config` is present.
- `main.cpp`: added a small SDL2 runtime check that initializes SDL, prints the compiled SDL version and shows a small window for 1 second when SDL2 is available.

Why your build failed (macOS)
- When configuring on macOS, CMake attempted to compile Objective-C test code required by the SDL2 build system. The configure step failed with a linker error `ld: library 'System' not found` which usually indicates the macOS SDK or Xcode Command Line Tools are missing or not configured.

What to do next (fix environment + build)
1. Install Xcode Command Line Tools (required for compiling system frameworks like Cocoa):

```bash
xcode-select --install
```

Follow the prompt and install. If you have Xcode.app installed, ensure the developer directory is set:

```bash
sudo xcode-select -s /Applications/Xcode.app/Contents/Developer
```

2. (Optional) If you prefer using Homebrew-provided SDL2 instead of fetching, install it:

```bash
brew update
brew install sdl2 pkg-config
```

3. Reconfigure and build (from project root):

```bash
cmake -S . -B cmake-build-debug -G "Ninja" -DUSE_FETCH_SDL2=ON
cmake --build cmake-build-debug --config Debug
```

If CMake still cannot find the macOS SDK or you need to point CMake to a specific SDK, you can set the sysroot when configuring:

```bash
cmake -S . -B cmake-build-debug -G "Ninja" -DUSE_FETCH_SDL2=ON -DCMAKE_OSX_SYSROOT=$(xcrun --show-sdk-path)
```

Or if you'd like to force the use of an installed Homebrew SDL2 (fallback), configure with Homebrew prefix:

```bash
cmake -S . -B cmake-build-debug -G "Ninja" -DCMAKE_PREFIX_PATH=/opt/homebrew
```

4. Run the produced binary (adjust path if needed):

```bash
./cmake-build-debug/cgrapchstd2
```

You should see output similar to:

```
Hello and welcome to C++!
...
Compiled with SDL 2.x.y
```

or a small window titled "SDL2 test" will appear briefly.

If you run into further errors during configure or build, please copy the terminal output and I will help diagnose and adjust the CMake options.
