#!/bin/bash
# Starts the test Android (headless), everything kept inside sdk/
cd "$(dirname "$0")"; R=$(cygpath -m "$PWD/sdk")
export ANDROID_SDK_ROOT=$R ANDROID_HOME=$R ANDROID_USER_HOME=$R/home ANDROID_AVD_HOME=$R/home/avd ANDROID_EMULATOR_HOME=$R/home
exec sdk/emulator/emulator.exe -avd bench -no-window -no-audio -no-boot-anim -no-snapshot -no-metrics "$@"
