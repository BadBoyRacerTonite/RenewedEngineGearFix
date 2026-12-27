# RenewedEngine for Android

Not playable yet: this folder holds what the port needs. The sound simulation, the gearboxes and the car sheets are the
same code as on Windows (`../core`).

- `shim/`: the few SSE functions the synth uses, for ARM
- `speedtest/`: an app that measures if a phone is fast enough
- `vm.sh`: starts a test Android on the PC
- `sdk/`: Google's Android tools (not in the repository): `ndk`, `build-tools`, `platforms`, `platform-tools`, `emulator`
  and `system-images`, laid out as Android Studio does
