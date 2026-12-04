# Build status and reproduction

## Status

- Host regression tests passed for commit cf1890ffcd4cbf549a7b764e8ce50e206829b0d8: https://github.com/Psdroid09/PSVshellPlus-468MHz-PSD09/actions/runs/47420535653
- Both Vita binaries were built from the open VitaSDK route and passed container and linkage checks; neither has been tested on hardware. The 468 MHz selector comes from RaanGi's fork; an upstream discussion also identifies 468 MHz as the plausible extra clock: https://github.com/Electry/PSVshell/pull/28#issuecomment-1472738748
- Host tests mock the selector and cannot establish its physical clock rate. RaanGi and GrapheneCt use different multiplier values for 500 MHz, so this must be measured independently.
- The original projects use Sony SDK/PAF headers, proprietary compiler tools, and a PSVita Visual Studio platform. A public PAF installer exists (https://github.com/Princess-of-Sleeping/vitasdk-paf-component), and the [Linux build](../tools/vitasdk/README.md) uses it to compile both modules without changing the original Visual Studio projects.

## Build using an authorized existing SDK

1. Use Windows with the original compatible Visual Studio PSVita integration, authorized installed SDK, PAF dependencies, and taiHEN stubs available to the linker.
2. Open a developer PowerShell and set SCE_PSP2_SDK_DIR to the SDK installation.
3. From repository root run `powershell -File scripts/build-vita.ps1`. If MSBuild isn't on PATH, pass its full path with -MSBuild.
4. The script invokes the original Release|PSVita solution, checks fresh SCE outputs, stages both plugins and the original RCO, and computes SHA256 hashes.
5. Follow docs/VALIDATION.md before distributing or installing. No SDK files are included or distributed here.

The script itself has not been executed against a real SDK. Successful host CI is not evidence of a successful Vita build.
