# Quick Reference - Android Build Commands

## Build Commands

```bash
# Navigate to project
cd /Users/ozgurcimen/Workspace/sectionlab/cgrapchstd2/target/android

# Clean build
./gradlew clean assembleDebug

# Build without cache
./gradlew clean assembleDebug --no-build-cache

# Build with verbose output
./gradlew assembleDebug --info

# Check for dependency conflicts
./gradlew dependencies

# Build release (if configured)
./gradlew assembleRelease

# Fast incremental build
./gradlew assembleDebug
```

## Device Deployment

```bash
# Install APK
adb install -r app/build/outputs/apk/debug/app-debug.apk

# Install and run
adb install -r app/build/outputs/apk/debug/app-debug.apk && \
adb shell am start -n org.example.cgrapchstd2/.MainActivity

# Uninstall
adb uninstall org.example.cgrapchstd2

# Check if installed
adb shell pm list packages | grep cgrapchstd2
```

## Debugging

```bash
# View logs
adb logcat

# Filter SDL logs
adb logcat | grep SDL

# Filter app logs
adb logcat | grep cgrapchstd2

# Crash logs
adb logcat | grep FATAL

# Clear logcat
adb logcat -c

# Export logs to file
adb logcat > logcat.log

# Real-time monitoring
adb logcat -c && adb logcat | grep -E "SDL|cgrapchstd2|Exception"
```

## APK Information

```bash
# APK location
app/build/outputs/apk/debug/app-debug.apk

# APK size
ls -lh app/build/outputs/apk/debug/app-debug.apk

# APK signature
jarsigner -verify -verbose app/build/outputs/apk/debug/app-debug.apk

# Native library architecture
file app/build/intermediates/cxx/Debug/*/lib/*/*/*.so
```

## Gradle Properties

```bash
# Key properties file
gradle.properties

# Contents (current):
android.useAndroidX=true
android.enableJetifier=true
android.suppressUnsupportedCompileSdk=35
org.gradle.jvmargs=-Xmx1536m
```

## Build.gradle Key Settings

```groovy
namespace "org.example.cgrapchstd2"
compileSdkVersion 35
minSdkVersion 21
targetSdkVersion 35
sourceCompatibility JavaVersion.VERSION_11
targetCompatibility JavaVersion.VERSION_11

ndk {
    abiFilters "armeabi-v7a", "arm64-v8a", "x86", "x86_64"
}
```

## AndroidManifest.xml Configuration

```xml
<!-- No package attribute (moved to build.gradle) -->
<manifest xmlns:android="http://schemas.android.com/apk/res/android">
    <activity 
        android:name="org.example.cgrapchstd2.MainActivity"
        android:exported="true"
        android:screenOrientation="landscape"
        android:theme="@android:style/Theme.NoTitleBar.Fullscreen">
```

## Troubleshooting

```bash
# Clear Gradle cache
rm -rf ~/.gradle/caches

# Clear build files
./gradlew clean

# Clear Android build cache
rm -rf app/build

# Rebuild from scratch
./gradlew clean assembleDebug

# Check Java version
java -version

# Set Java home if needed
export JAVA_HOME=/Library/Java/JavaVirtualMachines/temurin-11.jdk/Contents/Home

# Verify NDK is accessible
ls $ANDROID_SDK_HOME/ndk/*/toolchains/
```

## Performance Optimization

```bash
# Parallel build
./gradlew assembleDebug -x --parallel

# Daemon optimization
export GRADLE_OPTS="-Xmx4096m"

# Skip tests
./gradlew assembleDebug -x test

# Skip resource validation (if needed)
# android.disableResourceValidation=true
```

## File Locations

```
Project Root:
/Users/ozgurcimen/Workspace/sectionlab/cgrapchstd2/

Android App:
target/android/

Build Output:
target/android/app/build/

APK Output:
target/android/app/build/outputs/apk/debug/

Native Libraries:
target/android/app/build/intermediates/cxx/

SDL2 Sources:
app/src/main/java/org/libsdl/app/

Game Code:
game/src/game/

Engine Code:
engine/src/
```

## Configuration Files

```
Key Files:
- app/build.gradle               (Main build config)
- gradle.properties              (Gradle/Android props)
- app/src/main/AndroidManifest.xml (App manifest)
- app/src/main/cpp/CMakeLists.txt  (C++ build config)

Important Paths:
- ~/.gradle/                     (Gradle cache)
- $ANDROID_SDK_HOME/             (Android SDK)
- $ANDROID_SDK_HOME/platforms/   (Platform SDKs)
- $ANDROID_SDK_HOME/ndk/         (NDK)
```

## Environment Variables

```bash
# Android SDK (if not auto-detected)
export ANDROID_SDK_HOME=$HOME/Library/Android/sdk

# Java Home
export JAVA_HOME=/Library/Java/JavaVirtualMachines/temurin-11.jdk/Contents/Home

# Gradle Options
export GRADLE_OPTS="-Xmx1536m"

# NDK specific
export ANDROID_NDK_HOME=$ANDROID_SDK_HOME/ndk/25.1.8937393
```

## Status Indicators

| Build | Status | Command |
|-------|--------|---------|
| Debug | ✅ | `./gradlew assembleDebug` |
| Release | ⏳ | `./gradlew assembleRelease` |
| Tests | ⏳ | `./gradlew test` |
| Lint | ⏳ | `./gradlew lint` |

## Known Issues & Solutions

```
Issue: Duplicate Kotlin stdlib
Solution: Already fixed in build.gradle (lines 51-54)

Issue: Missing SDL methods
Solution: Already fixed (SDL2 files updated)

Issue: compileSdk 35 warning
Solution: Already fixed in gradle.properties (line 5)

Issue: android:exported warning
Solution: Already fixed in AndroidManifest.xml

Issue: Namespace error
Solution: Already fixed in build.gradle (line 4)
```

---

**Last Updated**: March 3, 2026
**Build Status**: ✅ SUCCESSFUL
**Version**: 1.0

