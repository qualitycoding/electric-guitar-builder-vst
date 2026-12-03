---
id: L-20261204T100000Z-plan-deliverable-never-built-and-never-checked
title: The plan's named deliverable, a VST3 plug-in, was never built in v1 or amendment 03, and neither CI nor the retrospective noticed
status: active
supersedes: []
recurrence_of: L-20261004T102010Z-plan-controls-not-traced-to-delivery
occurrences: 1
severity: High
tags: [domain:audio, tech:juce, tech:github-actions, phase:retrospective, kind:verification-gap]
recorded_by: implementer
run: 20261111T150746Z-guitar-physics-research
recorded_at: 2026-12-04T10:00:00Z
---
## Trigger
A plan names a shipped artefact (here: a VST3 instrument on three desktop platforms), and the tests exercise a facade class with the same name pattern ("VST3 processor") instead of the artefact.
## What went wrong
`EgbAudioProcessor` was a plain facade, T-020 compared it with the headless renderer, `cmake/Desktop.cmake` declared a target that nothing included, and the CI uploaded a copy of the committed `reports/` folder as its "artefact". Green CI, a retrospective and a merge to the default branch all passed without a single plug-in binary existing. The owner found it by opening the Windows artefact and seeing an `.exe`.
## Correction
D-046: a real `juce::AudioProcessor` wrapper, a separate `plugin/` CMake project, three CI jobs that build the `.vst3` and run pluginval at strictness 5, and frozen tests T-056..T-061.
## Prevention rule
For every artefact the plan names as a deliverable, the plan and the retrospective list the file that a CI job produces and uploads, and the retrospective opens that artefact (type, size, entry points) before the run is called complete; a facade or stub that carries the artefact's name never satisfies it.
## Detection check
Each plan deliverable maps to a CI artefact whose contents were listed in the retrospective (file names, size, architecture); a CI artefact step that uploads checked-in files is itself a finding.
## Evidence
reports/a08_pluginval.md; plan D-046; the CI artefact `windows-x64-reports` before the fix (28 committed report files, byte-identical on all six platforms).
