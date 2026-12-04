# Open VitaSDK kernel build

This Linux build produces the kernel module only. It does not replace the original Visual Studio build or build the Shell module. Do not install it as a release: no hardware test, frequency measurement or CapUnlocker test has been performed.

Tested with VitaSDK snapshot sdk-snapshot-20261128.981.1 and the taiHEN v0.11 SDK archives. Set VITASDK and TAIHEN_SDK to their respective unpacked roots. Then run:

    bash tools/vitasdk/build-kernel.sh ./build-vitasdk-kernel
    python3 tests/test_clock_hook.py

The output was checked for a valid SCE header, and the input ARM executable linked without undefined symbols. The kernel user-export library ID and 15 function IDs were taken from the existing import archive in the repository. The code does not modify the resource file or shell. The shell still needs a PAF port: existing open PAF headers lack the original vector API, and the SceShell imports and C++ ABI still need validation.
