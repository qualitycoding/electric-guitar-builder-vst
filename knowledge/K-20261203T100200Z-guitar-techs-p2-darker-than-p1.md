---
id: K-20261203T100200Z-guitar-techs-p2-darker-than-p1
statement: "At matched pitch the Guitar-TECHS P2 direct-input notes carry 11-20 dB less energy above 2 kHz than P1 (median share of energy above 2 kHz in 0.2-0.7 s: MIDI 40-55 -59.8 vs -48.5 dB, MIDI 55-70 -56.8 vs -45.8 dB, MIDI 70-90 -43.4 vs -22.8 dB), so P2 was recorded with a darker pickup or tone setting than P1."
status: current
supersedes: []
tags: [subject:guitar-techs-dataset, domain:audio, phase:implementation]
applies_to_version: version-independent
source: { url: "", doi: "", title: "Own measurements, run 20261111T150746Z (reviews/G_LISTEN2_ROUND2_DIAGNOSIS.md)", locator: "P1 142 notes, P2 137 notes", accessed: "2026-11-20", tier: 1 }
confidence: verified
derived_from: []
discovered_by: implementer
run: 20261111T150746Z-guitar-physics-research
recorded_at: 2026-12-03T10:02:00Z
---
Existing parameters can approximate the P2 tone: three humbuckers in series with a 2000 pF cable gave a mean error of 18.9 dB against 41.8 dB for the default-like setup (scripts/fit_p2_config.py, fitted on 30 P2 notes outside the pair set).
