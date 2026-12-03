---
id: L-20261203T101700Z-ci-run-must-be-matched-to-the-head-sha
title: CI status was read from the newest listed run, which was the previous commit's, because runs for new pushes register late
status: active
supersedes: []
recurrence_of: null
occurrences: 1
severity: Low
tags: [tech:github-actions, phase:verification, kind:tooling]
recorded_by: implementer
run: 20261111T150746Z-guitar-physics-research
recorded_at: 2026-12-03T10:17:00Z
---
## Trigger
A push is followed by a poll for the newest run of the branch.
## What went wrong
gh run list returned the previous commit's run for minutes after the push; a loop that filtered on the head SHA timed out and a later check could have reported the old run's success as the new one's.
## Correction
Every CI wait now filters on the head SHA of the commit being reported and reports the SHA with the conclusion.
## Prevention rule
Report a CI result only together with the head SHA it belongs to; poll until a run for that SHA exists and is completed.
## Detection check
The report line contains the SHA and the run ID.
## Evidence
EXECUTION_LOG.md rows citing run IDs with SHAs.
