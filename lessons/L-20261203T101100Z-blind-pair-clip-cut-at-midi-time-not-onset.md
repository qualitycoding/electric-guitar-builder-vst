---
id: L-20261203T101100Z-blind-pair-clip-cut-at-midi-time-not-onset
title: Blind-pair reference clips were cut at the MIDI note time, about 25 ms after the real onset, so the pick attack was missing in 8 of 12 clips
status: active
supersedes: []
recurrence_of: L-20261203T101000Z-blind-pair-reference-sample-rate-mislabelled
occurrences: 1
severity: High
tags: [domain:audio, tech:cpp, phase:implementation, kind:verification-gap]
recorded_by: implementer
run: 20261111T150746Z-guitar-physics-research
recorded_at: 2026-12-03T10:11:00Z
---
## Trigger
A listening bundle cuts a recording by event times from a MIDI file that was not produced by the audio itself.
## What went wrong
The real onset of the held-out P2 notes precedes the MIDI time by 23.5-27.6 ms; the builder cut at the MIDI time, so the listener's 'different attack' in round 2 was partly a bundle artefact. The same code had cut every earlier round.
## Correction
D-043: cut the reference 5 ms before the onset found by the repository's own analyser, start the candidate note at 5 ms, and assert the alignment in T-027 against an independent call of the analyser.
## Prevention rule
Cut listening clips at an onset detected in the audio itself and assert the detected onset in the test; never trust annotation times for alignment.
## Detection check
T-027 fails when a clip starts more than 3 ms from analyser onset minus 5 ms (red-verified: worst correlation 0.000).
## Evidence
reports/reference_clip_correlation.json (round 3: offsets -5.0 ms in 12/12); G_LISTEN2_ROUND2_DIAGNOSIS.md.
