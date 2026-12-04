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
