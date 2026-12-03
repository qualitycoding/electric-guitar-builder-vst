# GATE G-LISTEN-2: blind realism and demo acceptance (round 4, owner extension)

Implementation commit: `bfe002c26ef2e5c916042c9ea8907c03bbdb80e1` on `ccr-8c6ea14a-9nm7iz`. Seed `20261115` (`20261111 + round 4`). Pass condition (frozen before listening): **no more than 8 of 12 correct** and no unresolved realism finding. Rounds 1-3 (12/12, 12/12, 11/12) are in `round-1/`, `round-2/` and `round-3/`. You extended the gate; I assumed two further rounds (4 and 5), so this is round 4 of 2; tell me if you want a different number.

## What changed since round 3 (D-044)

Round 3 scored 11/12, with the clips "very similar" and "more like a plucked string". The measured differences that were left were in the attack. One change: the speed of the engine's amplitude ramp. On 40 calibration recordings (P1, not the pair notes) the real 10-90% rise is 6.3 ms and the engine's was 10.3 ms; it is now 6.5 ms (`src/engine.cpp`, test T-054, red before and green after). The pairs, the tone configuration (three humbuckers in series, 2000 pF cable) and the alignment of the reference clips (5 ms before the detected onset) are as in round 3. The demos were re-rendered with the new ramp.

## Measured before you listen (`reports/a06_round4_measurements.md`, medians over the 12 pairs)

| Measure | Reference | Candidate (round 3 -> round 4) |
|---|---|---|
| 10-90% attack time | 5.4 ms | 9.1 -> 6.5 ms |
| envelope peak after clip start | 18.8 ms | 25.0 -> 15.3 ms |
| energy above 2 kHz, share of 0.2-0.7 s | -42.0 dB | -39.5 -> -43.3 dB |
| harmonics 2, 3, 4 re strongest (0.1-0.3 s) | -20.5, -35.1, -56.1 dB | -17.1, -41.0, -50.4 dB |
| level modulation of harmonics 2 / 3 | 0.64 / 0.52 dB | 0.41 / 0.57 dB |
| energy above 2 kHz, share of the first 50 ms | -30.4 dB | -39.1 -> -42.4 dB (duller than the real pick) |
| energy above 5 kHz, share of 0.2-0.7 s | -61.3 dB | -76.2 -> -81.9 dB (darker than the recordings) |

**Differences that remain:** the first 50 ms are duller than the real pick and the sustain is darker than the recordings above 5 kHz. If you still pick the references, please say what gives them away.

## 1. Download

- Everything as one zip: https://github.com/qualitycoding/electric-guitar-builder-vst/archive/refs/heads/gate-evidence/G-LISTEN-2.zip
- Single files: `https://raw.githubusercontent.com/qualitycoding/electric-guitar-builder-vst/gate-evidence/G-LISTEN-2/<path>` (round 4 is at the root of the branch)
- Play the 12 pairs in order, `pair_N_A.wav` then `pair_N_B.wav`, once each, on your own headphones. The side holding the reference is in `pairs/KEY.b64` (base64): **do not decode it until you have answered.**

## 2. Pairs (1.0 s, 44.1 kHz, 24-bit, -23 dBFS RMS, 10 ms end fade; reference clips correlate 1.000 with their sources and start 5.0 ms before the analyser's onset)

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

## 3. Demos (re-rendered; listening copies, raw renders and metadata beside them)

- **demo_pickup_load**: pot 250k/500k/1M at cable 600 pF (1-3), 250k at 200 pF (4) and 1500 pF (5); gain 28.0 dB. [1](https://raw.githubusercontent.com/qualitycoding/electric-guitar-builder-vst/gate-evidence/G-LISTEN-2/demos/a03/listen/demo_pickup_load-1.wav) , [2](https://raw.githubusercontent.com/qualitycoding/electric-guitar-builder-vst/gate-evidence/G-LISTEN-2/demos/a03/listen/demo_pickup_load-2.wav) , [3](https://raw.githubusercontent.com/qualitycoding/electric-guitar-builder-vst/gate-evidence/G-LISTEN-2/demos/a03/listen/demo_pickup_load-3.wav) , [4](https://raw.githubusercontent.com/qualitycoding/electric-guitar-builder-vst/gate-evidence/G-LISTEN-2/demos/a03/listen/demo_pickup_load-4.wav) , [5](https://raw.githubusercontent.com/qualitycoding/electric-guitar-builder-vst/gate-evidence/G-LISTEN-2/demos/a03/listen/demo_pickup_load-5.wav)
- **demo_body_type**: solid / chambered / hollow (1-3); gain 28.8 dB. [1](https://raw.githubusercontent.com/qualitycoding/electric-guitar-builder-vst/gate-evidence/G-LISTEN-2/demos/a03/listen/demo_body_type-1.wav) , [2](https://raw.githubusercontent.com/qualitycoding/electric-guitar-builder-vst/gate-evidence/G-LISTEN-2/demos/a03/listen/demo_body_type-2.wav) , [3](https://raw.githubusercontent.com/qualitycoding/electric-guitar-builder-vst/gate-evidence/G-LISTEN-2/demos/a03/listen/demo_body_type-3.wav)
- **demo_neck_joint**: bolt-on / set-neck / neck-through (1-3); gain 28.8 dB. [1](https://raw.githubusercontent.com/qualitycoding/electric-guitar-builder-vst/gate-evidence/G-LISTEN-2/demos/a03/listen/demo_neck_joint-1.wav) , [2](https://raw.githubusercontent.com/qualitycoding/electric-guitar-builder-vst/gate-evidence/G-LISTEN-2/demos/a03/listen/demo_neck_joint-2.wav) , [3](https://raw.githubusercontent.com/qualitycoding/electric-guitar-builder-vst/gate-evidence/G-LISTEN-2/demos/a03/listen/demo_neck_joint-3.wav)
- **demo_pluck_position**: pluck position 0.08 / 0.18 / 0.30 / 0.45 (1-4); gain 19.1 dB. [1](https://raw.githubusercontent.com/qualitycoding/electric-guitar-builder-vst/gate-evidence/G-LISTEN-2/demos/a03/listen/demo_pluck_position-1.wav) , [2](https://raw.githubusercontent.com/qualitycoding/electric-guitar-builder-vst/gate-evidence/G-LISTEN-2/demos/a03/listen/demo_pluck_position-2.wav) , [3](https://raw.githubusercontent.com/qualitycoding/electric-guitar-builder-vst/gate-evidence/G-LISTEN-2/demos/a03/listen/demo_pluck_position-3.wav) , [4](https://raw.githubusercontent.com/qualitycoding/electric-guitar-builder-vst/gate-evidence/G-LISTEN-2/demos/a03/listen/demo_pluck_position-4.wav)
- **demo_palm_mute**: palm mute 0 / 0.25 / 0.5 / 0.75 / 1.0 (1-5); gain 28.8 dB. [1](https://raw.githubusercontent.com/qualitycoding/electric-guitar-builder-vst/gate-evidence/G-LISTEN-2/demos/a03/listen/demo_palm_mute-1.wav) , [2](https://raw.githubusercontent.com/qualitycoding/electric-guitar-builder-vst/gate-evidence/G-LISTEN-2/demos/a03/listen/demo_palm_mute-2.wav) , [3](https://raw.githubusercontent.com/qualitycoding/electric-guitar-builder-vst/gate-evidence/G-LISTEN-2/demos/a03/listen/demo_palm_mute-3.wav) , [4](https://raw.githubusercontent.com/qualitycoding/electric-guitar-builder-vst/gate-evidence/G-LISTEN-2/demos/a03/listen/demo_palm_mute-4.wav) , [5](https://raw.githubusercontent.com/qualitycoding/electric-guitar-builder-vst/gate-evidence/G-LISTEN-2/demos/a03/listen/demo_palm_mute-5.wav)
- **demo_pick_angle**: pick angle 0 / 20 / 40 / 60 degrees (1-4); gain 30.8 dB. [1](https://raw.githubusercontent.com/qualitycoding/electric-guitar-builder-vst/gate-evidence/G-LISTEN-2/demos/a03/listen/demo_pick_angle-1.wav) , [2](https://raw.githubusercontent.com/qualitycoding/electric-guitar-builder-vst/gate-evidence/G-LISTEN-2/demos/a03/listen/demo_pick_angle-2.wav) , [3](https://raw.githubusercontent.com/qualitycoding/electric-guitar-builder-vst/gate-evidence/G-LISTEN-2/demos/a03/listen/demo_pick_angle-3.wav) , [4](https://raw.githubusercontent.com/qualitycoding/electric-guitar-builder-vst/gate-evidence/G-LISTEN-2/demos/a03/listen/demo_pick_angle-4.wav)

## 4. Metrics

- 51/51 frozen tests pass (release, reference cache present); ASan and UBSan 49 tests each, 0 findings (`reports/a06_s111_suite.txt`). 24 demo files, settings differ in every pair (`reports/a03_demo_checks.txt`).

## 5. Questions (key not disclosed)

1. For each pair 1-12, which clip is the reference, A or B?
2. Do any demos sound unrealistic, synthetic, discontinuous, excessively noisy or otherwise unacceptable: which, and at what time? What gives away the clips you pick as not real, if anything?
3. Do the pickup-load, body-type, neck-joint and pluck-position demos change the sound plausibly?
4. Should the project proceed, rescope or stop?

## 6. Responses

`proceed` (only with <= 8/12 correct and no unresolved realism finding); `proceed-abx`; `proceed-with-rescope: <text>`; `stop`; `extend-rounds: <n>`.

Reference attribution: Guitar-TECHS (Pedroza, Abreu, Corey, Roman), Zenodo record 14963133, CC BY 4.0; clips windowed, resampled to 44.1 kHz, loudness-matched and faded; no endorsement implied.

## 7. Evidence record

Branch `gate-evidence/G-LISTEN-2`, marker commit `daaf16c3d4f7d163f00204010996c2185f92a270` ([gate-evidence G-LISTEN-2] round 4); zip verified with `sha256sum -c SHA256SUMS` (0 failures). Hashes of the pairs and listening copies:

```
8e86a0b68385bfb5feca94421bd9ca90ae1ee7e803f7d1e739e7b05367540a28  demos/a03/listen/demo_body_type-1.wav
075e91707c0ec32cc34529e55cf202c033bbe007d7a10a705ab4579504544280  demos/a03/listen/demo_body_type-2.wav
b172c30924ee6b54a40dbe819889716eb9520d8c149cf6e209e07339ff6f90e1  demos/a03/listen/demo_body_type-3.wav
4160edbe8211b529a911bbe89da77129264dde1d428aaa1746d9422d0a163039  demos/a03/listen/demo_neck_joint-1.wav
0632ce11b7861ae62e3f83c0b14601a2e69859c4c5dd672b5ecda18c236be057  demos/a03/listen/demo_neck_joint-2.wav
d9b15ca694167d8c004b6fcb80bd36d47c663f46d0588fb331351eba119797f9  demos/a03/listen/demo_neck_joint-3.wav
94646a9e55a2f28384d4963fbf4fa98e47b5bcceff3049b0a62deedd69d52ddc  demos/a03/listen/demo_palm_mute-1.wav
8653d49f9e9b807100d8c7728574ed962c1f20712ab126f87ac8cd9dd3380c37  demos/a03/listen/demo_palm_mute-2.wav
bcea8cf45a3dd7fcc48715d44decc93dfec21fa921546fd0c60885587b45fca7  demos/a03/listen/demo_palm_mute-3.wav
f75030ab96286b86a05815688d762c716d2851b11f9c17149ed66ba4520e4d56  demos/a03/listen/demo_palm_mute-4.wav
b9ef0fd39cc66d6ed0a73a6d845f97cc179836833aab84505b551a5ec43052ca  demos/a03/listen/demo_palm_mute-5.wav
ad7258cb39ad6b65dd0dead555de29a3c73906f331dcba63317669e4041e5af6  demos/a03/listen/demo_pick_angle-1.wav
40d9af5df6128e7df6179a04a27191f6906c08f98996bca930a1122d9d83dde5  demos/a03/listen/demo_pick_angle-2.wav
dc62e995a98a2dec5e3c011dfb53856b40bc23421c870721aec686222339a198  demos/a03/listen/demo_pick_angle-3.wav
97dec77a1646afe3a29c92482647f067d99667cf7aea2e0249ef95ca7af7a09a  demos/a03/listen/demo_pick_angle-4.wav
b455df4e59ddad95680fd37cb68a5e730cd421836611fd707736f55298808131  demos/a03/listen/demo_pickup_load-1.wav
f8948ea555bc6b5e6b35bb1a17419f75df86d4d582869298068e37f8f837cb9f  demos/a03/listen/demo_pickup_load-2.wav
4ba83137d8ea9fd01ac4a604daf6b7334b0f7cf53fb00cc827b43b8c068d1537  demos/a03/listen/demo_pickup_load-3.wav
90e772871a76a12a7ad8e8f2a8b89dfb251729bdc2f1149153dc382abbeae71f  demos/a03/listen/demo_pickup_load-4.wav
49754a5053854c21ce004279e7eed16da084dd0715da399f347a87f966a11991  demos/a03/listen/demo_pickup_load-5.wav
3a27f0707dc17fb555f669166b683355e3348ca0cbb10950a0aefb6181b521d4  demos/a03/listen/demo_pluck_position-1.wav
d3658c0caa68e526fa9cc6538ed19e0f9737af6663fc7265643e2024031994d8  demos/a03/listen/demo_pluck_position-2.wav
d5fd62fff6ffb3315f9a639b15f971aacc34ca4727ee04b5352d78480dc12928  demos/a03/listen/demo_pluck_position-3.wav
eb19d80fdf9e3d623417a2f24e9165ee936cc797ada4967f2ad8fec2f37d6244  demos/a03/listen/demo_pluck_position-4.wav
ef6f52b0c5aa2fdc22eed826eb890bf1545b8f59a5b10d6090cb0f99b5057789  demos/a03/listen/GAINS.json
b94315966e75afd7ad347e7dd3699345764615717b3994c68ca265c7b3bbd05d  pairs/pair_10_A.wav
eb3bc9e87e09a2bec56760719f20790cfc1644245655fb111e47e94179180351  pairs/pair_10_B.wav
db379a58a1d728e7946e770dc7ac39a61370d5b7295b4de10b76b08c6f92a02a  pairs/pair_11_A.wav
06c4ca96844cd338b8335b4a69eaaf96ed932a62218fad0832565cad49c3311b  pairs/pair_11_B.wav
7c40c98d1872328f1ad66de3580ad7491cc0812eb754c41854459236db6e60bb  pairs/pair_12_A.wav
7589a54dbd2b5a5525bef32ac0bfefaca712bbc52d66bde90c2761c096e5997b  pairs/pair_12_B.wav
a352aeaf991d9f8d7a2ad0e22b9fd0a13720b74c03a7015f1e0fb6333d87ccf1  pairs/pair_1_A.wav
81b1284892ef6e8599a7a8ee12e8d3e63e0b063d24c13a03998811f004505ba9  pairs/pair_1_B.wav
78e02d72c7188dbe98c1a0133c107a5b6b7e72adb0c3b00ff1272c43d9665b3e  pairs/pair_2_A.wav
7f0172eab6bb16875f8b4849d3fe57cbe65babe68fc77211d3c4f1426e350c12  pairs/pair_2_B.wav
027e22353271dba6387d530ef1f0a7ba3d1033c2a08daf4a6cf530005c0cc11f  pairs/pair_3_A.wav
db7129dd825c28dd55c0db730a6bf305dda5a38a4126ccf6dffba41843beb6c8  pairs/pair_3_B.wav
5d908c1e2026189df7af35f5a441a57898acc86e90c9a1fdacaa3b5a994a8e2d  pairs/pair_4_A.wav
a299a407eb19dcb0a9189438288e59cd169c53c8465400aa14a906bf81602a5d  pairs/pair_4_B.wav
6b96cb107d50b4f22135b3ee3282e5aec60c1abc4611117e4e4fe1ad0314e19a  pairs/pair_5_A.wav
00bd84ed912d7cdbaf48d6d54a95349c0418388c3c3588cc60e881099fb96a57  pairs/pair_5_B.wav
c71904724bcc985cbcf1c6b1e78dca331f1a8affd5a9c79deb40e0ed27d132fb  pairs/pair_6_A.wav
c2acefae8b7eff8f568f32185375d8d3f883d6e51fec89c344b5fd98ef1dc924  pairs/pair_6_B.wav
1255d7ee9ee2be554e86ddd7d48a0d1fbc368876a068ad78821ae90c373bb1c6  pairs/pair_7_A.wav
0dfebe2db277c2eb81c12706d71ad3841c55004b5cd21be3822dfe47e46fd891  pairs/pair_7_B.wav
c7daf7d5ed61b9abe98965061221d389661488c8efd365fee0acf2b34d4e3548  pairs/pair_8_A.wav
57a4303c92c25c6c9ce58f33fb7e173f33d2d201bff265165d8a6a5825d1297d  pairs/pair_8_B.wav
fc1bb561d352cecbeb58b48b9ee0dfcf4c26505be8f68ecf9d4a214fec1c1480  pairs/pair_9_A.wav
a186fcc47f460bf520c0c76ae3b31c8696c49e694a0d86679cc2d2ff1f00d5bb  pairs/pair_9_B.wav
```
