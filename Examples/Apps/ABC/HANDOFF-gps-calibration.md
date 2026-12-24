# Handoff: GPS and manual altitude calibration for ABC

**Status: on hold, 2026-12-24.** Code is written but has never been compiled, tested or run.
The phone reference already gives an altitude, so there was no pressing need.

## Where ABC stands
- Branch `abc-app`, based on `sdk-v1.8.0` (watch firmware 1.8.0).
- `Examples/Apps/ABC` is copied unchanged from upstream
  [PR #400](https://github.com/UNAWatch/una-sdk/pull/400) (by NoviZXC). The rest of that PR
  (Nap, the sleep mode message, the ABI 4 bump, simulator changes, host tests) was left out.
- Built and installed on the watch. Screens and readings have not been checked here.

## Why
The 1.8.0 kernel sets the sea-level reference (P0) only from an altitude the phone app sends
(`Backend::onWriteReferenceLocation`), stores it, and recomputes P0 from it at boot. Watch GPS
fixes do not feed it. Without a phone, ABC shows "Not calibrated". An app can calibrate itself
with no kernel change.

## The patch
`gps-calibration-wip.patch`, in this folder. From the repo root:

```bash
git apply Examples/Apps/ABC/gps-calibration-wip.patch
```

- R1 on the altitude face opens a menu: GPS calibrate, Set altitude, Reset climb, and
  Clear calibration (only when one exists). L1/L2 move, R1 selects, R2 goes back.
- `GpsCalibrator.hpp`: drops the first 10 good fixes, averages the next 30, accepts HDOP <= 2.5,
  gives up after 180 s. These numbers are guesses.
- Set altitude: steps of 5 m or 10 ft, repeating while L1/L2 is held.
- The service keeps its own P0 in `calibration.bin`, which overrides the kernel's until cleared.
- Adds `Tests/Host/apps/ABC/GpsCalibrator_test.cpp`, not yet listed in
  `Tests/Host/CMakeLists.txt`.

## To finish
1. Apply the patch and build (commands below); fix compile errors.
2. Add the test to `Tests/Host/CMakeLists.txt` (and `Examples/Apps/ABC/Software/Libs/Header`
   to its include paths). PR #400 has ABC's own two tests and the matching lines.
3. Run the LVGL simulator (`Software/Apps/LVGL-GUI/simulator`) and check the menu, GPS and
   edit screens.
4. Check on the watch, outdoors, with real button presses (hold-to-repeat especially).

```bash
export UNA_SDK="$PWD" PATH="$HOME/dev/una-venv/bin:$PATH"
A=Examples/Apps/ABC
cmake -G "Unix Makefiles" -S $A/Software/Apps/ABC-CMake -B $A/build && cmake --build $A/build -j8
```

## Open questions
- Should a newer phone reference replace a calibration made on the watch? As written it never
  does. Comparing P0 values will not work, because the kernel recomputes P0 at every boot.
- GPS altitude is often 10 to 30 m out, so a phone reference may well be better.
- A calibration goes stale as the weather changes; nothing shows its age.
