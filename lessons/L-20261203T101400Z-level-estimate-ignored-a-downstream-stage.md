---
id: L-20261203T101400Z-level-estimate-ignored-a-downstream-stage
title: A level estimate for the precursor ignored the pickup electrical stage and was 12 dB too loud in the default configuration
status: active
supersedes: []
recurrence_of: null
occurrences: 1
severity: Medium
tags: [domain:audio, tech:cpp, phase:implementation, kind:wrong-assumption]
recorded_by: implementer
run: 20261111T150746Z-guitar-physics-research
recorded_at: 2026-12-03T10:14:00Z
---
## Trigger
A signal is scaled relative to an estimate of another signal that passes through stages the first one bypasses.
## What went wrong
The first precursor level was set from the modal amplitudes alone. It matched in the dark configuration used for calibration (-29.6 dB) and was -17 dB in the default, which failed T-054; a magnitude-only estimate with the pickup biquads did not help because the pickup paths add coherently.
## Correction
The estimate now sums the three pickup paths coherently with their biquad responses and adds the oscillators in power; measured -29 to -33 dB re steady in three configurations and seven notes.
## Prevention rule
Calibrate a relative level in at least two structurally different configurations and compare against measured output, not only the configuration used to choose the constant.
## Detection check
A table of measured level against target for the default and one other configuration appears in the decision record.
## Evidence
plan D-045; T-054 failure at the first attempt.
