---
id: L-20261203T101000Z-blind-pair-reference-sample-rate-mislabelled
title: The blind-pair builder wrote 48 kHz reference samples into 44.1 kHz files, so every reference played 1.47 semitones sharp and 8.8% fast
status: active
supersedes: []
recurrence_of: L-20261106T010000Z-verify-blind-references-against-sources
occurrences: 1
severity: High
tags: [domain:audio, tech:cpp, phase:implementation, kind:verification-gap]
recorded_by: implementer
run: 20261111T150746Z-guitar-physics-research
recorded_at: 2026-12-03T10:10:00Z
---
## Trigger
A listening bundle builder copies samples of a recording whose sample rate differs from the bundle rate.
## What went wrong
T-027 copied 44100 consecutive source samples of a 48 kHz recording into a 44.1 kHz file without resampling. The reference side of G-LISTEN rounds 1-4 and 1 and 2 of G-LISTEN-2 came from this builder; its correlation with the correctly resampled source was 0.008-0.071 against a requirement of 0.99. It was found by S-108 step 4, not by a test.
## Correction
D-040: resample the window to the bundle rate; T-027 now asserts every reference side correlates >= 0.99 with an independent decode of its source.
## Prevention rule
Every file in a listening bundle that derives from a source recording is checked against an independently decoded and resampled source (correlation >= 0.99) in a frozen test, and the check runs before any round is issued.
## Detection check
T-027 fails when a reference side is not the resampled source window (red-verified in D-040).
## Evidence
reports/reference_clip_correlation.json (round 1 evidence: 12/12 below 0.04); plan D-040.
