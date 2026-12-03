---
id: L-20261203T101600Z-worktree-removal-followed-a-symlink
title: A convenience symlink in a temporary worktree was committed by 'git add -A' and removing the worktree deleted the real directory it pointed to
status: active
supersedes: []
recurrence_of: null
occurrences: 1
severity: Low
tags: [tech:git, phase:implementation, kind:tooling]
recorded_by: implementer
run: 20261111T150746Z-guitar-physics-research
recorded_at: 2026-12-03T10:16:00Z
---
## Trigger
A temporary git worktree is given a symlink to a shared directory so tests can run in it.
## What went wrong
The planner commit used 'git add -A' and recorded the symlink; 'git worktree remove --force' then followed the link and emptied the shared .tools directory, which broke the locked Python packages until they were reinstalled.
## Correction
The symlink was removed from both branches and .tools reinstalled.
## Prevention rule
Never symlink shared state into a temporary worktree; add named files only; copy instead of link.
## Detection check
git ls-files shows no symlinks; 'git add' is never used with -A in a worktree that holds links.
## Evidence
Commit f564975 and its follow-up on the generation branch.
