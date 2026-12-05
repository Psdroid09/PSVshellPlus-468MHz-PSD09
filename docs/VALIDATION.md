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

## Low-overhead HUD refresh

- All HUD modes read FPS at most 20 times per second. Mini, Full and Dev also cap CPU statistics reads at 20 per second. Dev cycles the Venezia monitor at most 10 times per second. Memory and battery refresh rates are unchanged.
- These limits affect the overlay's statistics, not game FPS or the per-frame FPS calculation in the kernel. The Shell continues to retarget the kernel counter when switching apps, including between overlay refreshes.
- Check that switching between game and LiveArea still updates the FPS target, that newly opened overlays update immediately, and that toggling Dev still releases the monitor. Compare the same game area at a fixed clock, using HUD Off, Micro and Mini. The simulation verifies call limits, not how much CPU time or RAM is saved on a console.

## Quick-menu idle work

- If an insertion request has not found the quick-menu widgets within 500 ms, limit widget lookups to 10 per second until found. Do not give up on a slow menu. After a successful attach, unregister the search as before and start at normal speed when the next search is scheduled.
- With the HUD off, leave a game running, then open and close the PS menu several times. Check that controls appear promptly, do not duplicate, and update after clock changes. Repeat during a game-to-LiveArea transition.
- Clock-label updates skip text preparation if values have not changed, and skip invalid reads. The Dev HUD avoids string construction between metric refreshes. These changes do not touch clock selection, profiles or the kernel.
