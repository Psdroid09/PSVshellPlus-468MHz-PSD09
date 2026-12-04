# Open VitaSDK build

This Linux route builds both PSVshellPlus modules and preserves the original
quick-menu RCO. It does not replace or require the Visual Studio build.

## Toolchain

- VitaSDK x86_64 GNU snapshot `sdk-snapshot-20261128.981.1`.
- taiHEN SDK archive from yifanlu/taiHEN v0.11.
- Princess-of-Sleeping/vitasdk-paf-component at `9a68b07aa2d7247a756765bf154f292cda20aed3`.
- GrapheneCt/ScePaf-RE at `b76d6ae00516b107d37e7e8a1a16211e3b729a07`.
- Linux host tools: git, patch, tar, make, a C/C++ compiler and Python 3.

Set `VITASDK` and `TAIHEN_SDK` to the unpacked SDKs and `PAF_COMPONENT`
and `PAF_REPO` to the two Git checkout roots. The build copies the
pinned revisions into its output and does not patch either checkout in place.

    bash tools/vitasdk/build-all.sh ./new-vitasdk-build
    python3 tests/test_clock_hook.py

Output: `new-vitasdk-build/dist` contains the matching kernel, Shell,
original RCO and SHA256 manifest. Both modules link without unresolved
symbols. The validator checks ARM FSELF metadata and Shell imports against
the kernel exports, including the ARM clock setter. The original callback
mask, foreground app sentinels and HUD fade enum values were checked
against upstream's public PSVshellPlus v1.4 release. These are static
checks, not a guarantee of 3.60 or CapUnlocker compatibility.

For the kernel alone, only `VITASDK` and `TAIHEN_SDK` are needed:

    bash tools/vitasdk/build-kernel.sh ./new-kernel-build

No physical-console test has been performed. Do not merge or mark this as a
stable release until the checklist in docs/VALIDATION.md has been run.
