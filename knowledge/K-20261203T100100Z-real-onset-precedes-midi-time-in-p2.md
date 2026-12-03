---
id: K-20261203T100100Z-real-onset-precedes-midi-time-in-p2
statement: "In the Guitar-TECHS P2 single-note set the audio onset found by scripts/analyse_reference.py precedes the MIDI note time by 23.5 to 27.6 ms in all 12 notes used for the blind pairs, so clips cut at the MIDI time lose the pick attack."
status: current
supersedes: []
tags: [subject:guitar-techs-dataset, domain:audio, phase:implementation]
applies_to_version: version-independent
source: { url: "", doi: "", title: "Own measurements, run 20261111T150746Z (reviews/G_LISTEN2_ROUND2_DIAGNOSIS.md)", locator: "12 pair notes, onset search +-120 ms", accessed: "2026-11-20", tier: 1 }
confidence: verified
derived_from: []
discovered_by: implementer
run: 20261111T150746Z-guitar-physics-research
recorded_at: 2026-12-03T10:01:00Z
---
In 8 of the 12 clips the envelope at the MIDI time was already 0.69-1.00 of its peak. Informs D-043 and the T-027 alignment check.
