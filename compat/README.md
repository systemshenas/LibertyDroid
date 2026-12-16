# LibertyDroid Custom 1.0.2-test
X9a Stable is a test preset (640x480, 30 fps, fixed 550 m view and 60% detail, 15% population, shadows and reflection AA off, low reflections, lighting reuse off). Select Manual for the old controls. Existing overrides are backed up and restored at next launch. Run the host-side profile test with JDK 17+ using javac -d out/test compat/StableProfile.java compat/tests/StableProfileTest.java and java -ea -cp out/test com.gta4port.StableProfileTest. No hardware stability claim.
This alternate Android build uses the original v1.0.0 native libraries. The original Graphics screen is unchanged. Play opens an Android dialog with saved display settings. The app ID differs from upstream, so import your own supported disc in this app. No data migration. No game files or signing material are committed here.

Experimental: the bridge relies on the exported ReXGlue settings of this exact release. It writes them before nativeStart. VGA also supplies 4:3 display bounds at startup. 40 and 45 use software pacing. A failure to resolve settings offers a fallback to defaults. Device testing is pending.

Build on Linux with JDK 21, Android platform 34, Build Tools 35 and an Android NDK. From repository root, place the unmodified upstream release as release.apk (hash checked in pack.py), set ANDROID_HOME and ANDROID_NDK_HOME, and run the following. Use a personal keystore outside the repository. Do not commit any outputs.

```bash
set -eu
bt="$ANDROID_HOME/build-tools/35.0.0"
jar="$ANDROID_HOME/platforms/android-34/android.jar"
mkdir -p out/classes out/dex
"$ANDROID_NDK_HOME/toolchains/llvm/prebuilt/linux-x86_64/bin/aarch64-linux-android29-clang" -shared -fPIC -O2 -Wl,-z,max-page-size=16384 compat/display.c -ldl -o out/libdisplay.so
javac -source 8 -target 8 -bootclasspath "$jar:$bt/core-lambda-stubs.jar" -d out/classes compat/*.java
"$bt/d8" --min-api 29 --lib "$jar" --output out/dex $(find out/classes -name '*.class')
"$bt/aapt2" compile --dir compat/res -o out/res.zip
"$bt/aapt2" link -I "$jar" --manifest compat/AndroidManifest.xml -o out/base.apk out/res.zip
python3 compat/pack.py
"$bt/zipalign" -f -p 4 out/custom.apk out/aligned.apk
"$bt/apksigner" sign --ks "$KEYSTORE" --out out/custom-signed.apk out/aligned.apk
"$bt/apksigner" verify --verbose out/custom-signed.apk
```

The test build used Zig 0.13 targeting aarch64-linux-android with libdl imports instead of NDK clang. Host test: gcc -Icompat compat/tests/check.c -o out/check && out/check. The test mocks library resolution, not Android execution.
