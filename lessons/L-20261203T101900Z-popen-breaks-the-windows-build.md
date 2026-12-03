---
id: L-20261203T101900Z-popen-breaks-the-windows-build
title: A demo tool used popen() and failed to compile on the Windows runner
status: active
supersedes: []
recurrence_of: null
occurrences: 1
severity: Low
tags: [tech:cpp, tech:github-actions, phase:implementation, kind:tooling]
recorded_by: implementer
run: 20261111T150746Z-guitar-physics-research
recorded_at: 2026-12-03T10:19:00Z
---
## Trigger
A new command-line target is added to a cross-platform CMake project and built only on Linux before the push.
## What went wrong
egb_demo called popen/pclose for a SHA-256 and gmtime; the windows-x64 job failed to compile.
## Correction
Replaced by an embedded SHA-256, gmtime_s/gmtime_r and a platform string.
## Prevention rule
Do not use POSIX-only calls in code that CMake builds on every platform; build or compile-check new targets for the other platforms' APIs before pushing.
## Detection check
grep new sources for popen, fork, unistd.h and gmtime(.
## Evidence
CI run 46926364375 (failed) then success.
