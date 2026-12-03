---
id: K-20261203T100000Z-real-pluck-onset-has-a-pick-contact-precursor
statement: "In Guitar-TECHS direct-input notes the sound begins with a noise-like pick-contact lead-in at about -30 dB re the steady level for roughly 7-9 ms before the string releases and the level jumps to full (P1 median -31 to -38 dB then half height near 12.5 ms; P2 -26 to -31 dB then a jump at 14 ms; 1 ms RMS windows, clips starting 5 ms before the detected onset)."
status: current
supersedes: []
tags: [subject:electric-guitar-pluck-onset, domain:audio, phase:implementation]
applies_to_version: version-independent
source: { url: "", doi: "", title: "Own measurements, run 20261111T150746Z (reviews/G_LISTEN2_ROUND4_DIAGNOSIS.md)", locator: "P1 40 notes velocity >= 100; P2 12 pair notes", accessed: "2026-11-20", tier: 1 }
confidence: verified
derived_from: []
discovered_by: implementer
run: 20261111T150746Z-guitar-physics-research
recorded_at: 2026-12-03T10:00:00Z
---
Measured on the recordings with scripts in the repository (1 ms RMS profile re the 20-40 ms level). Informs D-045 and T-055. The engine implements a 7 ms body delay with a precursor at -30 dB re the estimated steady output.
