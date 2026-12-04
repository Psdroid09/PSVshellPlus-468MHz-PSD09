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
