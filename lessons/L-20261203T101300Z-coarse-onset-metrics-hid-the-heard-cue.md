---
id: L-20261203T101300Z-coarse-onset-metrics-hid-the-heard-cue
title: Onset metrics on a 100 Hz envelope (10-90% rise, peak time) matched the recordings while the listener still heard the attack; only a 1 ms profile showed the missing pick-contact precursor
status: active
supersedes: []
recurrence_of: L-20261106T180100Z-frozen-metric-caps-the-property-under-listening
occurrences: 1
severity: High
tags: [domain:audio, phase:implementation, kind:verification-gap]
recorded_by: implementer
run: 20261111T150746Z-guitar-physics-research
recorded_at: 2026-12-03T10:13:00Z
---
## Trigger
A listener reports a cue ('the attack') that the existing metrics say is matched.
## What went wrong
Rounds 3 and 4 kept 11/12 while the 10-90% rise (6.5 vs 5.4 ms) and envelope peak looked close. The 1 ms RMS profile of the first 40 ms showed the recordings start at about -30 dB for 7-9 ms before the string releases, and the engine started at full level.
## Correction
D-045: measured the time-resolved profile on both recording sets, added the precursor and a 7 ms body delay, and froze T-055.
## Prevention rule
When a listener names a cue, measure it at a resolution finer than the cue's duration (here 1 ms for a 10 ms event) on both the reference and the candidate before changing the engine.
## Detection check
The diagnosis file contains a table of the named cue at the resolution of the cue.
## Evidence
reviews/G_LISTEN2_ROUND4_DIAGNOSIS.md; plan D-045.
