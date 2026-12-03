---
id: L-20261203T101200Z-reference-sets-differ-in-recording-configuration
title: The two halves of a reference dataset were assumed to share one recording configuration; the held-out half was 11-20 dB darker above 2 kHz
status: active
supersedes: []
recurrence_of: null
occurrences: 1
severity: Medium
tags: [domain:audio, phase:implementation, kind:wrong-assumption]
recorded_by: implementer
run: 20261111T150746Z-guitar-physics-research
recorded_at: 2026-12-03T10:12:00Z
---
## Trigger
An engine is calibrated on one recording set and judged against a held-out set of the same dataset.
## What went wrong
P1 (calibration) and P2 (held-out) differ in tone: median energy above 2 kHz at MIDI 70-90 is -22.8 dB (P1) and -43.4 dB (P2); the engine's default was calibrated to P1 and was 30 dB brighter than P2 in the blind pairs.
## Correction
D-043: fitted one candidate configuration from existing parameters on 30 P2 notes that are not among the pair notes (mean error 41.8 dB to 18.9 dB).
## Prevention rule
Before a held-out listening test, compare the spectral balance of calibration and held-out sets at matched pitch and fit any configuration on held-out notes that are not in the listening set.
## Detection check
The bundle report states the calibration-vs-held-out spectral difference and the fit set.
## Evidence
reviews/G_LISTEN2_ROUND2_DIAGNOSIS.md; reports/a04_p2_config_fit.json.
