---
id: L-20261204T100100Z-fp-contract-flag-only-inside-the-avx2-branch
title: A determinism compiler flag was set only inside the x86 AVX2 branch, so ARM builds rendered differently for different host block sizes
status: active
supersedes: []
recurrence_of: null
occurrences: 1
severity: Medium
tags: [domain:audio, tech:cmake, tech:cpp, phase:implementation, kind:verification-gap]
recorded_by: implementer
run: 20261111T150746Z-guitar-physics-research
recorded_at: 2026-12-04T11:00:00Z
---
## Trigger
A build relies on a compiler flag for bit-identical results and sets it inside a platform-specific condition.
## What went wrong
`-ffp-contract=off` was added only when the AVX2 flag was available, so the linux-arm64 and macos-arm64 contract binaries let the compiler fuse multiply-adds differently in the vector loop and the tail loop. The engine's output then depended on the host block size at the last bit; T-057 (bit-identical output at block sizes 512, 37 and 4096) failed at 37 on both ARM jobs and passed everywhere else. T-010 had not caught it because it repeats one configuration on one platform.
## Correction
The flag now applies to every non-MSVC build (root `CMakeLists.txt`); the plug-in project already set it for ARM.
## Prevention rule
A flag that the design needs for determinism is set unconditionally per toolchain family, never as a side effect of enabling an unrelated optimisation, and a determinism test varies the host block size on every CI platform.
## Detection check
A test renders the same note at several block sizes on every platform and requires bit-identical output (T-057).
## Evidence
CI run 47202319098 (linux-arm64 and macos-arm64 fail T-057 at block 37); run 47203336653 (green).
