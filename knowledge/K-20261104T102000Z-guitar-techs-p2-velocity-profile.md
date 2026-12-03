---
id: K-20261104T102000Z-guitar-techs-p2-velocity-profile
statement: "The Guitar-TECHS P2 midi_allsinglenotes.mid has 137 note-ons and only six at velocity >= 100 (124, 115, 104, 103, 102, 101) while P1 has 138 of 142 at >= 100, so a pipeline that filters velocity >= 100 and takes 12 fails on P2 and must take the top N by velocity; the P2 direct-input WAV (48 kHz stereo 24-bit, bext and junk chunks) needs an fmt parser that handles non-data chunks."
status: current
supersedes: []
tags: [subject:guitar-techs-dataset, domain:audio, phase:implementation]
applies_to_version: version-independent
source: { url: "", doi: "", title: "Guitar-TECHS P2 midi_allsinglenotes.mid and directinput WAV (record 14963133)", locator: "midi_allsinglenotes.mid, 1493 bytes, byte-identical in the record's zip", accessed: "2026-11-04", tier: 1 }
confidence: verified
derived_from: []
discovered_by: planner
run: 20261104T013000Z-electric-guitar-builder-vst
recorded_at: 2026-11-04T10:20:00Z
---
Observed in run 20261104T013000Z; see readWav in src/contract_main.cpp for the chunk handling. P2 file length 158,976,690 bytes of audio data.
