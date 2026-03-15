This directory contains a minimal placeholder Android project so the top-level
CMake `android_build` target finds a Gradle project.

Notes:

 - This is a minimal scaffold. To build an APK you must install Android Studio
   and the Android SDK/NDK, or install Gradle on PATH.
 - To build the APK from the command line using the Gradle wrapper, run:

     cd target/android
     ./gradlew assembleDebug

 - If you want the Android project to compile your native `engine` code via
   Gradle/CMake, uncomment and configure the `externalNativeBuild` block in
   `app/build.gradle` and point `path` to `app/src/main/cpp/CMakeLists.txt`.
   Then edit that CMakeLists to include/link your engine sources.

 - If you prefer not to use Gradle, you can build native libs using the
   Android NDK and CMake toolchain file directly and then package an APK
   separately.


