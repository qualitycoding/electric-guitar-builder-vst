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

## 7. Evidence record

Branch `gate-evidence/G-LISTEN-2`, marker commit `6d92402284b90a1aa148b14a12c55c2412c41093` ([gate-evidence G-LISTEN-2] round 3); zip verified with `sha256sum -c SHA256SUMS` (0 failures). Hashes of the pairs and listening copies:

```
0211d25c6622812fbfa775ad902203728ab11989846226c00986a9c2c210907d  demos/a03/listen/demo_body_type-1.wav
7f5d113fe45028d7bb27d536ffb317cc157b1dec3fa87c296e18e07d9cb88bc5  demos/a03/listen/demo_body_type-2.wav
e6db02eec21fb3670e3b83e2b2b64d2397adbee012a184f5933c704f88bad076  demos/a03/listen/demo_body_type-3.wav
0c9af2dd3195dbd57e5558e0be8caf74ae44e7b29f9e45c1c82d234d6b59b727  demos/a03/listen/demo_neck_joint-1.wav
e0f92f781dd55070950e6eda58fa68efcc416b84ab3440b06ace87ee0d967280  demos/a03/listen/demo_neck_joint-2.wav
27082fd5683ed0b5b51204cd0c485b5af8f7701cc53111b3fc58e748b89c9a3d  demos/a03/listen/demo_neck_joint-3.wav
19bbb4d533e554107170817f350006dfed1ddba4198ebc6c21bca4921cb885e8  demos/a03/listen/demo_palm_mute-1.wav
ac9c953a0b1a61c0f13b222e26b81710845bef403b958a43b1ef027f0c93ac21  demos/a03/listen/demo_palm_mute-2.wav
8771b7e2726a1f301618d7ad5ad9485c66b51235c44890ac57e0d2f8c6f9d776  demos/a03/listen/demo_palm_mute-3.wav
e874fd61971b909aa71d2f6fb459e896b043f951b4e3dc8cf4c30955be7286d4  demos/a03/listen/demo_palm_mute-4.wav
f44b14abff0d428780ee325e05d94eee4056321138791d7cb73e6426d46a1d5d  demos/a03/listen/demo_palm_mute-5.wav
24a842d49844ae0195186a9eecd4313d105b1269b2d80401733c9f0c06cfdaf7  demos/a03/listen/demo_pick_angle-1.wav
23a5eb27cdc58476a03c2f8cecb04f1944d493ddf139bc84f20382ceca587dcc  demos/a03/listen/demo_pick_angle-2.wav
83caa025e9c41d5a3e082e543539de2586a8ba26d055782c5ca207a008b533fa  demos/a03/listen/demo_pick_angle-3.wav
abb78cee8c258a416ef14309ee2703b641fbba8a9f65af451795c825c2e03a37  demos/a03/listen/demo_pick_angle-4.wav
559e089c064c3a04d50e8df61c058e383e4cee4b98de1367535550526b7a95da  demos/a03/listen/demo_pickup_load-1.wav
ceebe292a7d1b77df51a09e4ea41d174482378d3209bb05c4ef8af19a32cae94  demos/a03/listen/demo_pickup_load-2.wav
707a9160ecbe340ae61f352f2a2da1eb512a408bbf6c7fffb6311ee6bf3e925d  demos/a03/listen/demo_pickup_load-3.wav
f6c5f4935199f657d6fecbd434d636a95eb21a5de8f62126807c2f4f00d78d7f  demos/a03/listen/demo_pickup_load-4.wav
0a07a06d2d7a225139fd4dff9d9088bd2125725a2fa73807470c0f77dc896589  demos/a03/listen/demo_pickup_load-5.wav
0ccfb2648cb9af6c6322d62a44e01bf84037f1a46aa47251fda1f4d2e0a13855  demos/a03/listen/demo_pluck_position-1.wav
4027610765557746a8f6f6f415696b86af1e63ef492af0eee3c3822f9f88f63e  demos/a03/listen/demo_pluck_position-2.wav
3696b07e6d74006c740b74976398b8616855c10fcdfea55f656efcddcf5c6626  demos/a03/listen/demo_pluck_position-3.wav
ae08df728c43e3cb652b073884a313f6196270f9b17085af1cb89f7393085071  demos/a03/listen/demo_pluck_position-4.wav
ef161ea997b5cb5555094ef8f21cb31e4895f189153fe2fef24eb3029bcf51dc  demos/a03/listen/GAINS.json
b94315966e75afd7ad347e7dd3699345764615717b3994c68ca265c7b3bbd05d  pairs/pair_10_A.wav
4a81dcf5976809965eb8022e7bdb6fe254f8155f2bba6ef442595095e983a0c1  pairs/pair_10_B.wav
f1d3fd3fe08bab11e504814120586505a0065fc8313bbe45678fdeb203ec56f7  pairs/pair_11_A.wav
06c4ca96844cd338b8335b4a69eaaf96ed932a62218fad0832565cad49c3311b  pairs/pair_11_B.wav
7589a54dbd2b5a5525bef32ac0bfefaca712bbc52d66bde90c2761c096e5997b  pairs/pair_12_A.wav
4845d9df4d614e7d0dc66daa8077bde26908996ca2d461ef8992b1f8ff82f21d  pairs/pair_12_B.wav
51d921b23a8539cdaea5338eaf48da191819f8cf60bb06a0cffa809c7f4247fc  pairs/pair_1_A.wav
a352aeaf991d9f8d7a2ad0e22b9fd0a13720b74c03a7015f1e0fb6333d87ccf1  pairs/pair_1_B.wav
cd3ac64c13dc7fe0da204af03f5b8b482fcf11dbcff43f779dda8a20d1304e44  pairs/pair_2_A.wav
78e02d72c7188dbe98c1a0133c107a5b6b7e72adb0c3b00ff1272c43d9665b3e  pairs/pair_2_B.wav
027e22353271dba6387d530ef1f0a7ba3d1033c2a08daf4a6cf530005c0cc11f  pairs/pair_3_A.wav
5acca89eb631c15fa0751640714bf315a95c98ff49019fddd211b656811d7f49  pairs/pair_3_B.wav
3a666b9d874fce45c0b2c0768e83ea21ee7fdebc0d8e9762c7c0a6c6328cb29c  pairs/pair_4_A.wav
a299a407eb19dcb0a9189438288e59cd169c53c8465400aa14a906bf81602a5d  pairs/pair_4_B.wav
38a7b04f7aba4ba63f7cf680bf14a363b7511eee882217013f43fcf1c5c41921  pairs/pair_5_A.wav
6b96cb107d50b4f22135b3ee3282e5aec60c1abc4611117e4e4fe1ad0314e19a  pairs/pair_5_B.wav
d3d11f25f71cc7479a8b30251ffda730e707fdc5fd5e516cd27e1eadb7d186d4  pairs/pair_6_A.wav
c71904724bcc985cbcf1c6b1e78dca331f1a8affd5a9c79deb40e0ed27d132fb  pairs/pair_6_B.wav
5de07b3efaf69fef191a8f26e6c77af0ef778b15ec711c934d645bf31eedb5aa  pairs/pair_7_A.wav
0dfebe2db277c2eb81c12706d71ad3841c55004b5cd21be3822dfe47e46fd891  pairs/pair_7_B.wav
971cdea6a541aaf142ba6d92ad9e800621d2ae14c8ab801e97819209b6dd17ca  pairs/pair_8_A.wav
c7daf7d5ed61b9abe98965061221d389661488c8efd365fee0acf2b34d4e3548  pairs/pair_8_B.wav
366c154701474fcb4d18b4e11a817176878fe417d99f1451b52fd0664fe31971  pairs/pair_9_A.wav
a186fcc47f460bf520c0c76ae3b31c8696c49e694a0d86679cc2d2ff1f00d5bb  pairs/pair_9_B.wav
```
