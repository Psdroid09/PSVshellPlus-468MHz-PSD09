# PSVshellPlus
Advanced OC&Info plugin for PS Vita

Provides fully GPU accelerated HUD, accurate memory and FPS tracking with full Quick Menu integration.

![alt text](https://github.com/GrapheneCt/PSVshellPlus/raw/main/guide.jpg)

## Installation
0. PSVshellPlus is not compatible with original PSVshell profiles. If you used PSVshell before, please manually clean ```ur0:data/PSVshell/profiles/``` before using PSVshellPlus
1. Download latest release
2. Install plugins:
```
*KERNEL
ur0:tai/PSVshellPlus_Kernel.skprx
*main
ur0:tai/PSVshellPlus_Shell.suprx
```
3. Copy ```psvshell_plugin.rco``` to ```ur0:data/PSVshell/psvshell_plugin.rco```
4. Reboot system

## Credits
Original [PSVshell](https://github.com/Electry/PSVshell) plugin by Electry - HUD layout


## PSD09: 468 MHz CPU option (development branch)
Adds an intermediate manual ARM clock between 444 and 500 MHz. Other clock tables and the original UI/profile format are unchanged. Hardware selector parameters referenced from [RaanGi/PSVshell](https://github.com/RaanGi/PSVshell/blob/master/src/oc.c); original PSVshellPlus by GrapheneCt remains MIT licensed.

**Development build compiled; not hardware-tested.** The [open VitaSDK build](tools/vitasdk/README.md) produces a matching kernel and Shell with the original RCO. The displayed 468 MHz is a software state marker after a successful selector request, not independent hardware measurement. Verify physical frequency, 444/468/500 transitions, profile reload, app switching, suspend/resume and CapUnlocker compatibility on firmware 3.60 before release. Do not load alongside another PSVshell variant.
