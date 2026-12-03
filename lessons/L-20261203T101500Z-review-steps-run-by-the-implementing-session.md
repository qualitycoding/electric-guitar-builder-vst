---
id: L-20261203T101500Z-review-steps-run-by-the-implementing-session
title: Code review and adversarial review were run by the same session that implemented the code, against the plan's fresh-context rule
status: active
supersedes: []
recurrence_of: null
occurrences: 1
severity: Medium
tags: [phase:verification, kind:process]
recorded_by: implementer
run: 20261111T150746Z-guitar-physics-research
recorded_at: 2026-12-03T10:15:00Z
---
## Trigger
A plan requires a fresh-context reviewer and the owner instructs the implementer to run the step itself.
## What went wrong
S-REVIEW and S-ADVERSARIAL were executed in the implementing session on the owner's instruction; the records say so, but the plan's independence was reduced and DEVIATIONS.md had no row until S-RETRO.
## Correction
Reduced independence is stated in both review records and now in DEVIATIONS.md; the review still found one High defect (unstable pickup filter below 11 kHz).
## Prevention rule
Record an owner-directed change of reviewer as a deviation at the moment it is made, with the independence it costs, and prefer a scripted adversarial harness that is committed.
## Detection check
DEVIATIONS.md has a row for every step whose tier or reviewer differs from the plan.
## Evidence
reviews/CODE_REVIEW_A03.md; reviews/ADVERSARIAL_REVIEW_A03.md; research/spikes/adversarial_a03.cpp.
