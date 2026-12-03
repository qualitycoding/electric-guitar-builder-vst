# VST3 plug-in: build and pluginval results (S-113, D-046)

pluginval v1.0.4 (release asset pinned by SHA-256 in the workflow), `--strictness-level 5 --validate-in-process`, run in CI on the built bundle.

| Platform | CI job | Run | Bundle binary | pluginval |
|---|---|---|---|---|
| Linux x86-64 (ubuntu-24.04, xvfb) | `vst3-linux-x64` | 47200179810 | `Contents/x86_64-linux/Electric Guitar Builder.so`, ELF x86-64, 10.8 MB, exports `GetPluginFactory`, `ModuleEntry`, `ModuleExit` | SUCCESS |
| macOS arm64 (macos-15) | `vst3-macos-arm64` | 47200179810 | `Contents/MacOS/Electric Guitar Builder`, Mach-O arm64 bundle, 8.6 MB, with `Info.plist` and `moduleinfo.json` | SUCCESS |
| Windows x64 (windows-2025, ClangCL) | `vst3-windows-x64` | 47200930058 (first attempt, run 47200179810, failed to compile: `M_PI` undeclared, fixed by defining `_USE_MATH_DEFINES` for the plug-in target) | `Contents/x86_64-win/Electric Guitar Builder.vst3`, PE32+ DLL x64, 7.9 MB, exports `GetPluginFactory`, `InitDll` | SUCCESS |

Each uploaded artefact (`vst3-<platform>`) holds the `.vst3` bundle and the pluginval output (`pluginval-out/`). The bundles are unsigned, are not installed anywhere and are not a release (A-011). The editor is the generic host-parameter editor (`GenericAudioProcessorEditor`); pluginval ran its GUI checks under xvfb on Linux and natively on Windows and macOS.

Not verified: loading the plug-in in a real DAW on any platform. The headless-processor tests T-056..T-060 and pluginval are the evidence; neither replaces a listening test in a host.
