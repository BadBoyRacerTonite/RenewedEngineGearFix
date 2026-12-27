# RenewedEngine speed test

Measures how much of a phone's CPU RenewedEngine's sound simulation needs. It is not the mod: no game, no sound.

- `native/bench.cpp`: the test (7 engines, near and far, then 20 s non-stop)
- `app/`: the app that runs it and shares the result
- `build.sh`: builds `out/RenewedEngineTest.apk`
- `RESULTS.md`: what real phones gave
