# G-LISTEN-2 round 2: diagnosis from the listener's words

Listener: 12/12 correct; non-real clips have "a different attack and ... more higher frequency energy". Measurements on the 12 round-2 pairs (reference vs candidate, medians; candidate worse in 12/12 pairs for every line):

| Measure | Reference | Candidate |
|---|---|---|
| Time of envelope peak after clip start | 2.5 ms | 21.4 ms |
| Energy above 2 kHz, share of 0-50 ms | -30.7 dB | -14.6 dB |
| Energy above 5 kHz, share of 0-50 ms | -61.1 dB | -49.4 dB |
| Energy above 2 kHz, share of 0.2-0.7 s | -42.6 dB | -13.6 dB |
| Energy above 5 kHz, share of 0.2-0.7 s | -60.8 dB | -51.4 dB |

## Finding 1: the pair builder cuts the reference after its real onset (defect in T-027, not in the engine)
The reference's detected onset (scripts/analyse_reference.py, +-120 ms search) is 23.5-27.6 ms **before** the MIDI note start in all 12 held-out P2 notes, but `t027` cuts each reference clip at the raw MIDI time. In 8 of the 12 clips the envelope at clip start is already 0.69-1.00 of its peak (reference envelope peaks 0-13 ms into the clip). The listener therefore hears references with the pick attack missing or truncated, against candidates that start from silence with a ~20 ms attack: a cue that does not depend on engine realism. The same defect was present in round 1 (and in G-LISTEN rounds 1-4). Round 2's attack remark cannot be attributed to the engine.

## Finding 2: sustained high-frequency energy is far too high (engine, real)
Above 2 kHz the candidate holds 29 dB more of its sustained energy than the references (-13.6 vs -42.6 dB), and its early harmonic levels re the strongest harmonic are h1 -8, h2 0, h3 -12, h4 -20 dB against reference 0, -22, -36, -57 dB (round-1 diagnosis). A pickup-position mismatch does not explain it: with the candidate set to a single neck pickup (150-170 mm, single coil or humbucker) the candidate still has h1 -10 to -14 dB below h2 and 2 kHz share -5 to -17 dB (default -11.6 dB, reference -42.6 dB).
The spectrum is shaped by D-026 (velocity transduction fm/f1, pluck law, pickup spatial/aperture terms) and the RLC stage (D-025, resonance ~6.6 kHz with default load); a mechanism that steepens the high-frequency slope conflicts with frozen tests that measure high bands (T-034, T-045, the T-026 gate and the 21-band reference gate), so it needs a recorded test amendment.

## Options (owner's gate decision)
1. Fix the pair builder (align the reference to its detected onset with a short pre-roll; candidate unchanged) and treat round 2 as not counting because of the bundle defect; rebuild round 2b with the same engine. Expect the brightness cue to remain.
2. Amend a high-frequency mechanism (with the test amendments it needs) and the pair builder together, and issue round 3 (the last round) with both.
3. `extend-rounds: <n>`, `proceed-with-rescope: <text>` or `stop`.
