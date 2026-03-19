# Kutay - Cross Platform 2d Game Engine based on SDL2

This project uses SDL2 and CMake, with native desktop output and a WebAssembly build under `target/web`.

## macOS build

If you hit a macOS configure error such as `ld: library 'System' not found`, your Xcode Command Line Tools or active SDK path are usually missing.

### 1. Install Xcode Command Line Tools

```bash
xcode-select --install
```

If you use the full Xcode app, make sure the developer directory is selected:

```bash
sudo xcode-select -s /Applications/Xcode.app/Contents/Developer
```

### 2. Optional: install Homebrew SDL2 tools

```bash
brew update
brew install sdl2 pkg-config
```

### 3. Configure and build

```bash
cmake -S . -B cmake-build-debug -G Ninja -DUSE_FETCH_SDL2=ON
cmake --build cmake-build-debug --config Debug
```

If you need to point CMake at the active macOS SDK explicitly:

```bash
cmake -S . -B cmake-build-debug -G Ninja -DUSE_FETCH_SDL2=ON -DCMAKE_OSX_SYSROOT=$(xcrun --show-sdk-path)
```

If you want to prefer a Homebrew installation of SDL2:

```bash
cmake -S . -B cmake-build-debug -G Ninja -DCMAKE_PREFIX_PATH=/opt/homebrew
```

### 4. Run

```bash
./target/macos/game
```

## WebAssembly build and run

The repository already includes a working browser build script at `target/web/build_wasm.sh` and a local server at `target/web/serve.sh`.

### 1. Make sure Emscripten is available

If `em++` is already on your `PATH`, you can build immediately.

If not, and you want to use the bundled SDK in this repo:

```bash
source ./external/emsdk/emsdk_env.sh
```

The build script also tries to source `external/emsdk/emsdk_env.sh` automatically when `em++` is not available.

### 2. Build the web version

```bash
bash ./target/web/build_wasm.sh
```

This generates:

- `target/web/game.html`
- `target/web/game.js`
- `target/web/game.wasm`

### 3. Run a local server

```bash
bash ./target/web/serve.sh 8000
```

Then open:

```text
http://localhost:8000/game.html
```

### 4. Alternative static server

If you prefer, you can also serve the generated files directly from `target/web`:

```bash
cd target/web
python3 -m http.server 8000
```

Then open:

```text
http://localhost:8000/game.html
```

## Notes

- The verified WebAssembly output directory in this repo is `target/web`.
- The documented web workflow above was tested with the existing repository scripts.
- Browser builds must be served over HTTP; opening `game.html` directly with `file://` is not reliable for `.wasm` assets.
