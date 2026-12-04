# 468 MHz validation checklist

The added option changes only the CPU path. The original release uses the Sony SDK and ScePaf; this repository does not ship those tools. A host test checks the actual C hook with mocks but cannot validate hardware or produce Vita binaries.

The [VitaSDK route](../tools/vitasdk/README.md) builds both ARM modules and checks the Shell imports against the kernel exports. The legacy Visual Studio route still needs the authorized Sony toolchain.

Before release:
- Use both modules from the same build and keep the original RCO.
- Test on 3.60 and 3.65 separately with a recovery path (hold L while booting to bypass taiHEN plugins where supported).
- Disable all other clock plugins for initial tests. Verify 444 -> 468 -> 500 -> 468 -> 444, CPU lock/unlock, profile reload, app switching and suspend/resume.
- Verify 468 with an independent measurement (hardware clock register or calibrated CPU benchmark); the HUD only reports software state. Compare with 444 and 500.
- Test with CapUnlocker only after independent baseline passes. Stop if GPU crash, reboot, overheating or incorrect clocks occur.

The development pair is compiled. It is not yet a hardware-verified release.

## HUD and menu lifecycle

- In a game, switch Off → Micro → Mini → Full → Dev → Off repeatedly. Check that FPS and CPU labels refresh and that the Dev monitor stops when leaving Dev.
- Open and close the quick menu repeatedly and switch between LiveArea and the game. Check for one set of controls and normal FPS target changes.
- Repeat 20 times, close the HUD and quick menu, then compare shell memory from an independent monitor after resources have had time to settle. Look for sustained growth across multiple batches, not a single difference from loading or caching.
- This branch does not validate hot-unloading the taiHEN modules. To replace or disable this plugin, use the normal reboot workflow.

## CapUnlocker 1.4 and independent CPU check

Code review against [upstream CapUnlocker v1.4](https://github.com/GrapheneCt/CapUnlocker/blob/a070e966abd1965b9f63f14e785790253fbd7083/main.c):
CapUnlocker modifies SceAppMgr and SceKernelThreadMgr, including the affinity
check. This branch of PSVshellPlus hooks display and power routines, not the
thread-affinity check. No direct overlapping hook was found in these sources.
This is not a runtime or plugin-load-order guarantee.

For a baseline and the combined setup, use the same console, keep non-CPU
clocks unchanged, and turn off the HUD during timing. Boot once with only
PSVshellPlus and then once with CapUnlocker added, changing no other plugins.
Continue using the same PSVshellPlus version for both. Do not edit the storage
plugins for this comparison.

Use the homebrew app in `tools/vita-check`: with the app open, set the CPU in
the Quick Menu, close the menu, pick the corresponding manual label using the
D-pad, and press Cross. Gather medians at 444 → 468 → 500 → 468 → 444.
Triangle requests a short thread on the fourth core and displays the CPU ID
from inside that thread or the returned error. This reports the app's actual
test, not whether CapUnlocker is definitely loaded or whether a game uses that
core. Check app switching and one suspend/resume separately. A faster and
repeatable result at 468 than at 444, and slower than at 500, supports an
intermediate performance step; timings alone do not prove exact MHz.
