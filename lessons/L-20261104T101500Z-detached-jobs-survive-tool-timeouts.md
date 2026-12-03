---
id: L-20261104T101500Z-detached-jobs-survive-tool-timeouts
title: Long runs launched in the foreground were killed by tool timeouts and container recycling left truncated artefacts
status: active
supersedes: []
recurrence_of: null
occurrences: 1
severity: Medium
tags: [tech:shell, phase:implementation, kind:environment]
recorded_by: planner
run: 20261104T013000Z-electric-guitar-builder-vst
recorded_at: 2026-11-04T10:15:00Z
---
## Trigger
A command that may run longer than about two minutes is started from a shell tool call, or a download is resumed across calls.
## What went wrong
A shell tool call that exceeds its deadline kills its process group, so background curls and builds died mid-write and left truncated artefacts; /var/tmp was wiped when the container recycled, losing the cmake package and build trees; combining curl -C - with -r miscomputed the resume offset.
## Correction
Long jobs were launched detached with setsid nohup, logs were polled on later calls, and deliverables and resumable downloads were kept on the persistent mount.
## Prevention rule
Launch anything longer than about two minutes with `setsid nohup sh script.sh > log 2>&1 < /dev/null &` and poll the log; keep deliverables and downloads on the persistent mount; never combine `curl -C -` with `-r`, append the missing tail of a fixed range explicitly.
## Detection check
No build or download is run in the foreground when it can exceed two minutes.
## Evidence
Implementation of the v1 run (run 20261104T013000Z).
