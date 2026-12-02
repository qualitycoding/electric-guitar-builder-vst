# GATE G-LISTEN-2: blind realism and demo acceptance (round 3, the last round)

Implementation commit: `32bff87b623356e413acde4244275cb22de06bac` on `ccr-8c6ea14a-9nm7iz`. Seed `20261114` (`20261111 + round 3`). Pass condition (frozen before listening): **no more than 8 of 12 correct** and no unresolved realism finding. Rounds 1 and 2 (12/12 each) are in `round-1/` and `round-2/`. After this round only `proceed` (if passed), `proceed-with-rescope`, `stop` or an owner `extend-rounds: <n>` remain.

## What changed since round 2 (D-043)

You heard a different attack and more high-frequency energy. Both causes were measured:

1. **The pairs were cut wrongly.** The real onset in the recordings is about 25 ms before the MIDI time, but the reference clips were cut at the MIDI time, so in 8 of 12 the pick attack was missing or already under way. Now each reference clip starts 5 ms before its detected onset (the repository's analyser; every clip checked, offset -5.0 ms in all 12) and the candidate note starts at 5 ms. This is a bundle defect, not an engine result: rounds 1 and 2 cannot be read as evidence about attack.
2. **The recordings are darker than the engine's default setup.** The held-out recordings carry 11-20 dB less energy above 2 kHz than the calibration recordings at the same pitch, and far less than the default engine (default: -13.6 dB of the sustained energy above 2 kHz, recordings: -42.6 dB). I searched the engine's existing settings on 30 recordings that are not among the 12 pair notes and found that **three humbuckers in series with a 2000 pF cable** matches best (mean error 41.8 dB for the default-like setup, 18.9 dB for this one; `scripts/fit_p2_config.py`). The candidate side of every pair uses it. No engine code changed since round 2; the demos keep the default settings.

## Measured before you listen (`reports/a05_round3_measurements.md`, medians over the 12 pairs)

| Measure | Reference | Candidate |
|---|---|---|
| energy above 2 kHz, share of 0.2-0.7 s | -42.0 dB | -39.5 dB (round 2: -13.6 dB) |
| harmonics 2, 3, 4 re strongest (0.1-0.3 s) | -20.5, -35.1, -56.1 dB | -19.1, -38.4, -48.2 dB |
| level modulation of harmonics 2 / 3 | 0.64 / 0.52 dB | 0.89 / 0.52 dB |
| 10-90% attack time | 5.4 ms | 9.1 ms |
| envelope peak after clip start | 18.8 ms | 25.0 ms |
| energy above 2 kHz, share of the first 50 ms | -30.4 dB | -39.1 dB (the real pick click is brighter) |
| energy above 5 kHz, share of 0.2-0.7 s | -61.3 dB | -76.2 dB (the candidate is darker than the real note up there) |

**Differences that remain:** the candidate's attack is slower and its early click is less bright than the real pick, and it is darker than the recordings above 5 kHz. If you still pick the references, please say what gives them away.

## 1. Download

- Everything as one zip: https://github.com/qualitycoding/electric-guitar-builder-vst/archive/refs/heads/gate-evidence/G-LISTEN-2.zip
- Single files: `https://raw.githubusercontent.com/qualitycoding/electric-guitar-builder-vst/gate-evidence/G-LISTEN-2/<path>` (round 3 is at the root of the branch)
- Play the 12 pairs in order, `pair_N_A.wav` then `pair_N_B.wav`, once each, on your own headphones. The side holding the reference is in `pairs/KEY.b64` (base64): **do not decode it until you have answered.** The demos below are from round 2 (engine unchanged, default settings).

## 2. Pairs (1.0 s, 44.1 kHz, 24-bit, -23 dBFS RMS, 10 ms end fade; reference clips correlate 1.000 with their sources)

- pair 1: https://raw.githubusercontent.com/qualitycoding/electric-guitar-builder-vst/gate-evidence/G-LISTEN-2/pairs/pair_1_A.wav , https://raw.githubusercontent.com/qualitycoding/electric-guitar-builder-vst/gate-evidence/G-LISTEN-2/pairs/pair_1_B.wav
- pair 2: https://raw.githubusercontent.com/qualitycoding/electric-guitar-builder-vst/gate-evidence/G-LISTEN-2/pairs/pair_2_A.wav , https://raw.githubusercontent.com/qualitycoding/electric-guitar-builder-vst/gate-evidence/G-LISTEN-2/pairs/pair_2_B.wav
- pair 3: https://raw.githubusercontent.com/qualitycoding/electric-guitar-builder-vst/gate-evidence/G-LISTEN-2/pairs/pair_3_A.wav , https://raw.githubusercontent.com/qualitycoding/electric-guitar-builder-vst/gate-evidence/G-LISTEN-2/pairs/pair_3_B.wav
- pair 4: https://raw.githubusercontent.com/qualitycoding/electric-guitar-builder-vst/gate-evidence/G-LISTEN-2/pairs/pair_4_A.wav , https://raw.githubusercontent.com/qualitycoding/electric-guitar-builder-vst/gate-evidence/G-LISTEN-2/pairs/pair_4_B.wav
- pair 5: https://raw.githubusercontent.com/qualitycoding/electric-guitar-builder-vst/gate-evidence/G-LISTEN-2/pairs/pair_5_A.wav , https://raw.githubusercontent.com/qualitycoding/electric-guitar-builder-vst/gate-evidence/G-LISTEN-2/pairs/pair_5_B.wav
- pair 6: https://raw.githubusercontent.com/qualitycoding/electric-guitar-builder-vst/gate-evidence/G-LISTEN-2/pairs/pair_6_A.wav , https://raw.githubusercontent.com/qualitycoding/electric-guitar-builder-vst/gate-evidence/G-LISTEN-2/pairs/pair_6_B.wav
- pair 7: https://raw.githubusercontent.com/qualitycoding/electric-guitar-builder-vst/gate-evidence/G-LISTEN-2/pairs/pair_7_A.wav , https://raw.githubusercontent.com/qualitycoding/electric-guitar-builder-vst/gate-evidence/G-LISTEN-2/pairs/pair_7_B.wav
- pair 8: https://raw.githubusercontent.com/qualitycoding/electric-guitar-builder-vst/gate-evidence/G-LISTEN-2/pairs/pair_8_A.wav , https://raw.githubusercontent.com/qualitycoding/electric-guitar-builder-vst/gate-evidence/G-LISTEN-2/pairs/pair_8_B.wav
- pair 9: https://raw.githubusercontent.com/qualitycoding/electric-guitar-builder-vst/gate-evidence/G-LISTEN-2/pairs/pair_9_A.wav , https://raw.githubusercontent.com/qualitycoding/electric-guitar-builder-vst/gate-evidence/G-LISTEN-2/pairs/pair_9_B.wav
- pair 10: https://raw.githubusercontent.com/qualitycoding/electric-guitar-builder-vst/gate-evidence/G-LISTEN-2/pairs/pair_10_A.wav , https://raw.githubusercontent.com/qualitycoding/electric-guitar-builder-vst/gate-evidence/G-LISTEN-2/pairs/pair_10_B.wav
- pair 11: https://raw.githubusercontent.com/qualitycoding/electric-guitar-builder-vst/gate-evidence/G-LISTEN-2/pairs/pair_11_A.wav , https://raw.githubusercontent.com/qualitycoding/electric-guitar-builder-vst/gate-evidence/G-LISTEN-2/pairs/pair_11_B.wav
- pair 12: https://raw.githubusercontent.com/qualitycoding/electric-guitar-builder-vst/gate-evidence/G-LISTEN-2/pairs/pair_12_A.wav , https://raw.githubusercontent.com/qualitycoding/electric-guitar-builder-vst/gate-evidence/G-LISTEN-2/pairs/pair_12_B.wav

## 3. Demos (listening copies; raw renders and metadata beside them)

- **demo_pickup_load**: pot 250k/500k/1M at cable 600 pF (1-3), 250k at 200 pF (4) and 1500 pF (5); gain 28.1 dB. [1](https://raw.githubusercontent.com/qualitycoding/electric-guitar-builder-vst/gate-evidence/G-LISTEN-2/demos/a03/listen/demo_pickup_load-1.wav) , [2](https://raw.githubusercontent.com/qualitycoding/electric-guitar-builder-vst/gate-evidence/G-LISTEN-2/demos/a03/listen/demo_pickup_load-2.wav) , [3](https://raw.githubusercontent.com/qualitycoding/electric-guitar-builder-vst/gate-evidence/G-LISTEN-2/demos/a03/listen/demo_pickup_load-3.wav) , [4](https://raw.githubusercontent.com/qualitycoding/electric-guitar-builder-vst/gate-evidence/G-LISTEN-2/demos/a03/listen/demo_pickup_load-4.wav) , [5](https://raw.githubusercontent.com/qualitycoding/electric-guitar-builder-vst/gate-evidence/G-LISTEN-2/demos/a03/listen/demo_pickup_load-5.wav)
- **demo_body_type**: solid / chambered / hollow (1-3); gain 28.9 dB. [1](https://raw.githubusercontent.com/qualitycoding/electric-guitar-builder-vst/gate-evidence/G-LISTEN-2/demos/a03/listen/demo_body_type-1.wav) , [2](https://raw.githubusercontent.com/qualitycoding/electric-guitar-builder-vst/gate-evidence/G-LISTEN-2/demos/a03/listen/demo_body_type-2.wav) , [3](https://raw.githubusercontent.com/qualitycoding/electric-guitar-builder-vst/gate-evidence/G-LISTEN-2/demos/a03/listen/demo_body_type-3.wav)
- **demo_neck_joint**: bolt-on / set-neck / neck-through (1-3); gain 28.8 dB. [1](https://raw.githubusercontent.com/qualitycoding/electric-guitar-builder-vst/gate-evidence/G-LISTEN-2/demos/a03/listen/demo_neck_joint-1.wav) , [2](https://raw.githubusercontent.com/qualitycoding/electric-guitar-builder-vst/gate-evidence/G-LISTEN-2/demos/a03/listen/demo_neck_joint-2.wav) , [3](https://raw.githubusercontent.com/qualitycoding/electric-guitar-builder-vst/gate-evidence/G-LISTEN-2/demos/a03/listen/demo_neck_joint-3.wav)
- **demo_pluck_position**: pluck position 0.08 / 0.18 / 0.30 / 0.45 (1-4); gain 19.2 dB. [1](https://raw.githubusercontent.com/qualitycoding/electric-guitar-builder-vst/gate-evidence/G-LISTEN-2/demos/a03/listen/demo_pluck_position-1.wav) , [2](https://raw.githubusercontent.com/qualitycoding/electric-guitar-builder-vst/gate-evidence/G-LISTEN-2/demos/a03/listen/demo_pluck_position-2.wav) , [3](https://raw.githubusercontent.com/qualitycoding/electric-guitar-builder-vst/gate-evidence/G-LISTEN-2/demos/a03/listen/demo_pluck_position-3.wav) , [4](https://raw.githubusercontent.com/qualitycoding/electric-guitar-builder-vst/gate-evidence/G-LISTEN-2/demos/a03/listen/demo_pluck_position-4.wav)
- **demo_palm_mute**: palm mute 0 / 0.25 / 0.5 / 0.75 / 1.0 (1-5); gain 28.8 dB. [1](https://raw.githubusercontent.com/qualitycoding/electric-guitar-builder-vst/gate-evidence/G-LISTEN-2/demos/a03/listen/demo_palm_mute-1.wav) , [2](https://raw.githubusercontent.com/qualitycoding/electric-guitar-builder-vst/gate-evidence/G-LISTEN-2/demos/a03/listen/demo_palm_mute-2.wav) , [3](https://raw.githubusercontent.com/qualitycoding/electric-guitar-builder-vst/gate-evidence/G-LISTEN-2/demos/a03/listen/demo_palm_mute-3.wav) , [4](https://raw.githubusercontent.com/qualitycoding/electric-guitar-builder-vst/gate-evidence/G-LISTEN-2/demos/a03/listen/demo_palm_mute-4.wav) , [5](https://raw.githubusercontent.com/qualitycoding/electric-guitar-builder-vst/gate-evidence/G-LISTEN-2/demos/a03/listen/demo_palm_mute-5.wav)
- **demo_pick_angle**: pick angle 0 / 20 / 40 / 60 degrees (1-4); gain 30.9 dB. [1](https://raw.githubusercontent.com/qualitycoding/electric-guitar-builder-vst/gate-evidence/G-LISTEN-2/demos/a03/listen/demo_pick_angle-1.wav) , [2](https://raw.githubusercontent.com/qualitycoding/electric-guitar-builder-vst/gate-evidence/G-LISTEN-2/demos/a03/listen/demo_pick_angle-2.wav) , [3](https://raw.githubusercontent.com/qualitycoding/electric-guitar-builder-vst/gate-evidence/G-LISTEN-2/demos/a03/listen/demo_pick_angle-3.wav) , [4](https://raw.githubusercontent.com/qualitycoding/electric-guitar-builder-vst/gate-evidence/G-LISTEN-2/demos/a03/listen/demo_pick_angle-4.wav)

## 4. Metrics

- 50/50 frozen tests pass, release with the reference cache present; ASan and UBSan 48 tests each, 0 findings (`reports/a05_s110_suite.txt`). T-027 now also checks that every reference clip starts within 3 ms of the analyser's onset minus 5 ms and correlates >= 0.99 with an independently decoded source.

## 5. Questions (key not disclosed)

1. For each pair 1-12, which clip is the reference, A or B?
2. Do any demos sound unrealistic, synthetic, discontinuous, excessively noisy or otherwise unacceptable: which, and at what time? What gives away the clips you pick as not real, if anything?
3. Do the pickup-load, body-type, neck-joint and pluck-position demos change the sound plausibly?
4. Should the project proceed, rescope or stop?

## 6. Responses

`proceed` (only with <= 8/12 correct and no unresolved realism finding); `proceed-abx`; `proceed-with-rescope: <text>`; `stop`; `extend-rounds: <n>`.

Reference attribution: Guitar-TECHS (Pedroza, Abreu, Corey, Roman), Zenodo record 14963133, CC BY 4.0; clips windowed, resampled to 44.1 kHz, loudness-matched and faded; no endorsement implied.
