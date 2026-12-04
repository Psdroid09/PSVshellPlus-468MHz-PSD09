# PSVitaCheck-PSD09

Standalone user-mode test; install the VPK with VitaShell and open its bubble.
The app does not write profiles, set clocks, install plugins, or retain data
after exit. Frequency labels are selected by the user, not measured by the app.
The timed work is fixed-length integer code on CPU 0 (five runs, median time).
Triangle requests a single normally scheduled thread on CPU 3 and verifies the
CPU ID inside the thread. An error or different ID is not a successful probe.

Build with the same VitaSDK snapshot used in the plugin, including its SDK
debug-screen sample: set `VITASDK`, then run
`bash tools/vita-check/build.sh ./new-check-build`.
See [the validation checklist](../../docs/VALIDATION.md) for the comparison.
