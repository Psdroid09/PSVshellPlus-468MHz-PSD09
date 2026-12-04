# 468 MHz validation checklist

The added option changes only the CPU path. The original release uses the Sony SDK and ScePaf; this repository does not ship those tools. A host test checks the actual C hook with mocks but cannot validate hardware or produce Vita binaries.

Public port research: VitaSDK and Princess-of-Sleeping/vitasdk-paf-component may enable a future full toolchain migration. A drop-in build has not been verified. Do not distribute the Sony SDK.

Before release:
- Build both original Visual Studio projects using a lawful compatible SDK/PAF environment; keep the original RCO.
- Test on 3.60 and 3.65 separately with a recovery path (hold L while booting to bypass taiHEN plugins where supported).
- Disable all other clock plugins for initial tests. Verify 444 -> 468 -> 500 -> 468 -> 444, CPU lock/unlock, profile reload, app switching and suspend/resume.
- Verify 468 with an independent measurement (hardware clock register or calibrated CPU benchmark); the HUD only reports software state. Compare with 444 and 500.
- Test with CapUnlocker only after independent baseline passes. Stop if GPU crash, reboot, overheating or incorrect clocks occur.

No compiled or hardware-verified release exists yet.
