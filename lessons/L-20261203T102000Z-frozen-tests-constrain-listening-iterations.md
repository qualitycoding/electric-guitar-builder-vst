---
id: L-20261203T102000Z-frozen-tests-constrain-listening-iterations
title: Frozen spectral tests made the mechanisms that the listening rounds needed expensive or impossible, and the plan had not mapped them
status: active
supersedes: []
recurrence_of: null
occurrences: 1
severity: Medium
tags: [phase:planning, kind:protocol]
recorded_by: implementer
run: 20261111T150746Z-guitar-physics-research
recorded_at: 2026-12-03T10:20:00Z
---
## Trigger
A plan has a listening gate with iteration rounds and frozen tests that measure the same spectral and onset quantities.
## What went wrong
Each round's diagnosis found mechanisms that the frozen suite blocks: a frequency-dependent damping term fails T-034, T-045 and the T-026 gate already at 0.5 n^2 dB/s; the onset ramp is pinned by the frozen mapping (attack 11.6 ms); the plan listed no such map, so every iteration began by discovering the constraint.
## Correction
D-042 to D-045 each recorded the tested and rejected mechanisms; one mechanism per round stayed inside the suite.
## Prevention rule
Proposed protocol wording for 3.10: when a plan has a listening gate, the plan includes a constraint map that names, for each candidate mechanism class (onset, damping, spectrum, pickup), the frozen tests that limit it and the amendment that would relax it.
## Detection check
The plan contains the constraint map before the first listening round.
## Evidence
D-042, D-044, D-045 in plan/DECISIONS.md; R-027, R-029.
