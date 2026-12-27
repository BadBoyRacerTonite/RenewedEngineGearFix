#!/bin/bash
# Builds the test app without Gradle: build.sh [check]  (check: also prints the sound's level, to compare builds)
# ABIS: which processors (default: phones only; add x86_64 for the emulator)
set -e
cd "$(dirname "$0")"
SDK=${SDK:-$(cd .. && pwd)/sdk}; NDK=$(ls -d "$SDK"/ndk/* | tail -1); BT=$(ls -d "$SDK"/build-tools/* | tail -1); JAR=$(ls "$SDK"/platforms/*/android.jar | tail -1)
export JAVA_HOME="C:/Program Files/Microsoft/jdk-21.0.13.21-hotspot"; J="$JAVA_HOME/bin"
ABIS=${ABIS:-"arm64-v8a armeabi-v7a"}; CHECK=OFF; [ "$1" = check ] && CHECK=ON
OUT=build/app-$CHECK; mkdir -p $OUT/lib $OUT/classes $OUT/dex $OUT/assets
MAKE="$NDK/prebuilt/windows-x86_64/bin/make.exe"
for abi in $ABIS; do (
  d=build/$abi-$CHECK
  cmake -S native -B $d -G "Unix Makefiles" -DCMAKE_MAKE_PROGRAM="$(cygpath -m "$MAKE")" -DCMAKE_TOOLCHAIN_FILE="$(cygpath -m "$NDK/build/cmake/android.toolchain.cmake")" \
    -DANDROID_ABI=$abi -DANDROID_PLATFORM=android-21 -DANDROID_STL=c++_static -DCMAKE_BUILD_TYPE=Release -DCHECK=$CHECK \
    -DCMAKE_EXE_LINKER_FLAGS="-Wl,-z,max-page-size=16384 -s" > $d.log 2>&1 && cmake --build $d -- -j6 >> $d.log 2>&1 || { tail -30 $d.log; exit 1; }
) & done; for j in $(jobs -p); do wait $j; done
mkdir -p build
put() { [ -f build/$1-$CHECK/bench ] || return 0; mkdir -p $OUT/lib/$2; cp build/$1-$CHECK/bench $OUT/lib/$2/$3; }
# a 64-bit phone runs both programs, a 32-bit one only the second
put arm64-v8a arm64-v8a libbench64.so; put armeabi-v7a arm64-v8a libbench32.so; put armeabi-v7a armeabi-v7a libbench32.so; put x86_64 x86_64 libbench64.so
cp -r ../../data/Realistic $OUT/assets/
"$J/javac" --release 11 -nowarn -cp "$(cygpath -m "$JAR")" -d $OUT/classes app/java/com/rxmii6z/renewedbench/*.java
"$J/java" -cp "$(cygpath -m "$BT/lib/d8.jar")" com.android.tools.r8.D8 --min-api 21 --lib "$(cygpath -m "$JAR")" --output $OUT/dex $OUT/classes/com/rxmii6z/renewedbench/*.class
"$BT/aapt2" link -o $OUT/base.apk --manifest app/AndroidManifest.xml -I "$(cygpath -m "$JAR")" -A $OUT/assets
cp $OUT/dex/classes.dex $OUT/; (cd $OUT && "$J/jar" uf base.apk classes.dex lib)
"$BT/zipalign" -f -p 4 $OUT/base.apk $OUT/aligned.apk
# a throwaway key, made on this PC: the app is only a test
[ -f build/test.jks ] || "$J/keytool" -genkeypair -keystore build/test.jks -storepass testtest -alias test -keyalg RSA -validity 10000 -dname "CN=RenewedEngine Test"
mkdir -p out; APK=out/RenewedEngineTest$([ $CHECK = ON ] && echo -check || true).apk
"$J/java" -jar "$(cygpath -m "$BT/lib/apksigner.jar")" sign --ks build/test.jks --ks-pass pass:testtest --out $APK $OUT/aligned.apk
ls -la $APK
