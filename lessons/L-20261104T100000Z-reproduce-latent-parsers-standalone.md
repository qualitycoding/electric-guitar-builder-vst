---
id: L-20261104T100000Z-reproduce-latent-parsers-standalone
title: A check that failed for reasons that did not add up hid a latent WAV parser bug until it was reproduced standalone
status: active
supersedes: []
recurrence_of: null
occurrences: 1
severity: Medium
tags: [tech:cpp, domain:audio, phase:implementation, kind:tooling]
recorded_by: planner
run: 20261104T013000Z-electric-guitar-builder-vst
recorded_at: 2026-11-04T10:00:00Z
---
## Trigger
A check keeps failing after the obvious cause (a truncated input file) was removed, and the same input parses in another tool.
## What went wrong
T-027 kept failing with 'P2 reference audio readable' even after the truncated WAV was replaced; the fmt-chunk fields in readWav were read one byte off and with swapped endianness, a defect from the first draft that no earlier test had reached because T-027 always failed earlier.
## Correction
Copying the exact readWav code into a 30-line standalone program reproduced the failure at once; the parser was fixed without touching unrelated code.
## Prevention rule
When a check fails for reasons that do not add up, extract the exact code path into a minimal standalone reproducer first; do not assume the harness, environment or data are at fault and do not add defensive changes to unrelated code.
## Detection check
A standalone reproducer exists for any failure that survived one data-side fix.
## Evidence
Implementation of S-004/S-006 in run 20261104T013000Z (v1).
