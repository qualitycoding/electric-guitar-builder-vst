# GATE G-LISTEN-2: blind realism and demo acceptance (round 5, the last round of the extension)

Implementation commit: `d739892784bdd0a607112a499c52c05221feb17a` on `ccr-8c6ea14a-9nm7iz`. Seed `20261116` (`20261111 + round 5`). Pass condition (frozen before listening): **no more than 8 of 12 correct** and no unresolved realism finding. Rounds 1-4 (12/12, 12/12, 11/12, 11/12) are in `round-1/` to `round-4/`. I assumed you meant two further rounds when you extended (rounds 4 and 5), so this is the last one unless you extend again.

## What changed since round 4 (D-045)

You found the clips almost indistinguishable and said the giveaway was the attack: the ones you picked sound like a pluck. I measured the first 40 ms at 1 ms resolution. A real pluck does not start at full level. For about 7-9 ms it is a quiet noise-like pick-contact lead-in (about -30 dB re the steady level), then the string releases and the level jumps. Both recording sets show this. My engine started at full level at once, 20 dB louder in the first 10 ms. Now the string body starts **7 ms after the note-on** and a low noise precursor at -30 dB re the note's steady output plays in front of it (test T-055, red before and green after; all 52 tests pass). The pairs, the tone configuration, the 5 ms alignment and the attack ramp are as in round 4. The demos were re-rendered.

**A consequence you should know:** the loud part of every note now follows the note-on by 7 ms (physically the pick contact). If you want this to be configurable, say so.

## Measured before you listen (`reports/a07_round5_measurements.md`, medians over the 12 pairs)

1 ms RMS level re the 20-40 ms level, dB (the candidate note starts at 5 ms):

| ms | 0 | 2 | 4 | 6 | 8 | 10 | 12 | 14 | 16 |
|---|---|---|---|---|---|---|---|---|---|
| reference | -31 | -29 | -27 | -28 | -26 | -21 | -23 | 0 | 0 |
| candidate round 4 | silent | silent | silent | -6 | -2 | 0 | 0 | 0 | 0 |
| candidate round 5 | silent | silent | silent | -31 | -30 | -31 | -13 | -3 | -1 |

| Measure | Reference | Candidate (round 4 -> round 5) |
|---|---|---|
| 10-90% attack time | 5.4 ms | 6.5 -> 6.4 ms |
| energy above 2 kHz, share of the first 50 ms | -30.4 dB | -42.4 -> -36.7 dB |
| energy above 2 kHz, share of 0.2-0.7 s | -42.0 dB | -43.3 -> -41.6 dB |
| harmonics 2, 3, 4 re strongest (0.1-0.3 s) | -20.5, -35.1, -56.1 dB | -14.7, -38.3, -44.7 dB (more upper-partial energy than the reference) |
| energy above 5 kHz, share of 0.2-0.7 s | -61.3 dB | -81.9 -> -80.6 dB (candidate far darker) |

**Differences that remain:** the candidate's first 5 ms are silent (its note starts at 5 ms while the reference's lead-in is already running at the clip start), harmonics 2 and 4 are stronger than the reference's, and the sustain is much darker than the recordings above 5 kHz. If you still pick the references, please say what gives them away.

## 1. Download

- Everything as one zip: https://github.com/qualitycoding/electric-guitar-builder-vst/archive/refs/heads/gate-evidence/G-LISTEN-2.zip
- Single files: `https://raw.githubusercontent.com/qualitycoding/electric-guitar-builder-vst/gate-evidence/G-LISTEN-2/<path>` (round 5 is at the root of the branch)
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

## 3. Demos (re-rendered with the precursor; listening copies, raw renders and metadata beside them)

- **demo_pickup_load**: pot 250k/500k/1M at cable 600 pF (1-3), 250k at 200 pF (4) and 1500 pF (5); gain 28.2 dB. [1](https://raw.githubusercontent.com/qualitycoding/electric-guitar-builder-vst/gate-evidence/G-LISTEN-2/demos/a03/listen/demo_pickup_load-1.wav) , [2](https://raw.githubusercontent.com/qualitycoding/electric-guitar-builder-vst/gate-evidence/G-LISTEN-2/demos/a03/listen/demo_pickup_load-2.wav) , [3](https://raw.githubusercontent.com/qualitycoding/electric-guitar-builder-vst/gate-evidence/G-LISTEN-2/demos/a03/listen/demo_pickup_load-3.wav) , [4](https://raw.githubusercontent.com/qualitycoding/electric-guitar-builder-vst/gate-evidence/G-LISTEN-2/demos/a03/listen/demo_pickup_load-4.wav) , [5](https://raw.githubusercontent.com/qualitycoding/electric-guitar-builder-vst/gate-evidence/G-LISTEN-2/demos/a03/listen/demo_pickup_load-5.wav)
- **demo_body_type**: solid / chambered / hollow (1-3); gain 28.9 dB. [1](https://raw.githubusercontent.com/qualitycoding/electric-guitar-builder-vst/gate-evidence/G-LISTEN-2/demos/a03/listen/demo_body_type-1.wav) , [2](https://raw.githubusercontent.com/qualitycoding/electric-guitar-builder-vst/gate-evidence/G-LISTEN-2/demos/a03/listen/demo_body_type-2.wav) , [3](https://raw.githubusercontent.com/qualitycoding/electric-guitar-builder-vst/gate-evidence/G-LISTEN-2/demos/a03/listen/demo_body_type-3.wav)
- **demo_neck_joint**: bolt-on / set-neck / neck-through (1-3); gain 28.9 dB. [1](https://raw.githubusercontent.com/qualitycoding/electric-guitar-builder-vst/gate-evidence/G-LISTEN-2/demos/a03/listen/demo_neck_joint-1.wav) , [2](https://raw.githubusercontent.com/qualitycoding/electric-guitar-builder-vst/gate-evidence/G-LISTEN-2/demos/a03/listen/demo_neck_joint-2.wav) , [3](https://raw.githubusercontent.com/qualitycoding/electric-guitar-builder-vst/gate-evidence/G-LISTEN-2/demos/a03/listen/demo_neck_joint-3.wav)
- **demo_pluck_position**: pluck position 0.08 / 0.18 / 0.30 / 0.45 (1-4); gain 19.3 dB. [1](https://raw.githubusercontent.com/qualitycoding/electric-guitar-builder-vst/gate-evidence/G-LISTEN-2/demos/a03/listen/demo_pluck_position-1.wav) , [2](https://raw.githubusercontent.com/qualitycoding/electric-guitar-builder-vst/gate-evidence/G-LISTEN-2/demos/a03/listen/demo_pluck_position-2.wav) , [3](https://raw.githubusercontent.com/qualitycoding/electric-guitar-builder-vst/gate-evidence/G-LISTEN-2/demos/a03/listen/demo_pluck_position-3.wav) , [4](https://raw.githubusercontent.com/qualitycoding/electric-guitar-builder-vst/gate-evidence/G-LISTEN-2/demos/a03/listen/demo_pluck_position-4.wav)
- **demo_palm_mute**: palm mute 0 / 0.25 / 0.5 / 0.75 / 1.0 (1-5); gain 28.9 dB. [1](https://raw.githubusercontent.com/qualitycoding/electric-guitar-builder-vst/gate-evidence/G-LISTEN-2/demos/a03/listen/demo_palm_mute-1.wav) , [2](https://raw.githubusercontent.com/qualitycoding/electric-guitar-builder-vst/gate-evidence/G-LISTEN-2/demos/a03/listen/demo_palm_mute-2.wav) , [3](https://raw.githubusercontent.com/qualitycoding/electric-guitar-builder-vst/gate-evidence/G-LISTEN-2/demos/a03/listen/demo_palm_mute-3.wav) , [4](https://raw.githubusercontent.com/qualitycoding/electric-guitar-builder-vst/gate-evidence/G-LISTEN-2/demos/a03/listen/demo_palm_mute-4.wav) , [5](https://raw.githubusercontent.com/qualitycoding/electric-guitar-builder-vst/gate-evidence/G-LISTEN-2/demos/a03/listen/demo_palm_mute-5.wav)
- **demo_pick_angle**: pick angle 0 / 20 / 40 / 60 degrees (1-4); gain 30.9 dB. [1](https://raw.githubusercontent.com/qualitycoding/electric-guitar-builder-vst/gate-evidence/G-LISTEN-2/demos/a03/listen/demo_pick_angle-1.wav) , [2](https://raw.githubusercontent.com/qualitycoding/electric-guitar-builder-vst/gate-evidence/G-LISTEN-2/demos/a03/listen/demo_pick_angle-2.wav) , [3](https://raw.githubusercontent.com/qualitycoding/electric-guitar-builder-vst/gate-evidence/G-LISTEN-2/demos/a03/listen/demo_pick_angle-3.wav) , [4](https://raw.githubusercontent.com/qualitycoding/electric-guitar-builder-vst/gate-evidence/G-LISTEN-2/demos/a03/listen/demo_pick_angle-4.wav)

## 4. Metrics

- 52/52 frozen tests pass (release, reference cache present); ASan and UBSan 50 tests each, 0 findings (`reports/a07_s112_suite.txt`). 24 demo files, settings differ in every pair (`reports/a03_demo_checks.txt`).

## 5. Questions (key not disclosed)

1. For each pair 1-12, which clip is the reference, A or B?
2. Do any demos sound unrealistic, synthetic, discontinuous, excessively noisy or otherwise unacceptable: which, and at what time? What gives away the clips you pick as not real, if anything?
3. Do the pickup-load, body-type, neck-joint and pluck-position demos change the sound plausibly?
4. Should the project proceed, rescope or stop?

## 6. Responses

`proceed` (only with <= 8/12 correct and no unresolved realism finding); `proceed-abx`; `proceed-with-rescope: <text>`; `stop`; `extend-rounds: <n>`.

Reference attribution: Guitar-TECHS (Pedroza, Abreu, Corey, Roman), Zenodo record 14963133, CC BY 4.0; clips windowed, resampled to 44.1 kHz, loudness-matched and faded; no endorsement implied.

## 7. Evidence record

Branch `gate-evidence/G-LISTEN-2`, marker commit `29288bb6dc53a65abdc62cd209812e2981c196d6` ([gate-evidence G-LISTEN-2] round 5); zip verified with `sha256sum -c SHA256SUMS` (0 failures). Hashes of the pairs and listening copies:

```
ea974047e23ca52cc731de2bbef775206d1a460ea6ccacd99b4cb523a1f6f387  demos/a03/listen/demo_body_type-1.wav
d574875a8fa813627fbe4c160f3b0fbd0abe5a2c514a04966d4656c8a3eaf77b  demos/a03/listen/demo_body_type-2.wav
a6793f09b2553c582f29fc4a738d0a8efd2ae341ef7b7403009997db729659ba  demos/a03/listen/demo_body_type-3.wav
ab31f74f960d3c9303110149ce3e63a7b69c296f0c694b9ce55c895dda765686  demos/a03/listen/demo_neck_joint-1.wav
f68273b64c643d1d4845d0b56492056d5e713d5f08482174a813f140eaae72ba  demos/a03/listen/demo_neck_joint-2.wav
3d50046a3b24a9aad313c28f6b4e4c3a43b2ef1430c0ed5661921cba2e51bf07  demos/a03/listen/demo_neck_joint-3.wav
a2ee33bddce3563d82bd37798b3d3ab225506b387149cfbad6effb5f72899594  demos/a03/listen/demo_palm_mute-1.wav
e26a933b1c90591b2f9cea67ba22960af68018e4ed202e79b8bc1f6523ca4783  demos/a03/listen/demo_palm_mute-2.wav
cb00e53d168e695120a345d6f9a9e65713e5da97c79f852765a9930d76f1d011  demos/a03/listen/demo_palm_mute-3.wav
556904341bf45101c217db3fd89e2ff9b018a199b999f86bf859cf4f171f2d33  demos/a03/listen/demo_palm_mute-4.wav
e7ebdb513a105a44fe131d813e26f3766594776d7aca476f82db94bbe9b8c41e  demos/a03/listen/demo_palm_mute-5.wav
d545d4cf9aa684c4e764cfb72d6af4e9c0bec95c6236baeffc76efa1a6fa2e37  demos/a03/listen/demo_pick_angle-1.wav
fb56bdfa0e9e1948a98dd1ef5d4ab91983c402ef533b32d8d2968d276a16fe5f  demos/a03/listen/demo_pick_angle-2.wav
51f207426ce0fa42197aad716735de54ef27389d3b0fcea74afcd16df1626971  demos/a03/listen/demo_pick_angle-3.wav
635728939cdbeeef84b5cdd99383493e41d89511ef8827601779e707584779c8  demos/a03/listen/demo_pick_angle-4.wav
8af4ef9194d6f3a46c986277948d83e58ab6d6f8eef5519e03edfca025540572  demos/a03/listen/demo_pickup_load-1.wav
155887f5667d207a7aefc636e52b813de955c2b47a4a5fbaebc7b5ed545d9cb5  demos/a03/listen/demo_pickup_load-2.wav
4528635d789dcdebf9f5beda508ed09c6633f145e383f708c9438c0c117d3438  demos/a03/listen/demo_pickup_load-3.wav
296176c27ac0b0b4464f796f917b66c38b601f17282f0b33c73f6d28679b8f7c  demos/a03/listen/demo_pickup_load-4.wav
51f76cd5b0f71bbb12f5fab43bf95f5373e0c29bff9611520b57328867ffe75c  demos/a03/listen/demo_pickup_load-5.wav
e7f1429b57e49eb35ba4d88ae6f021a8b755ca4051be5cb25b7fd12c544076ad  demos/a03/listen/demo_pluck_position-1.wav
f99b53d9775bd018d4ce43e586f0602fe09867111e87e4a36c8afb2625e88103  demos/a03/listen/demo_pluck_position-2.wav
aceaf4f19afda9207677bec418aaed5bc35af6e5c2685385063e981204855cbb  demos/a03/listen/demo_pluck_position-3.wav
5f29709a5cf750142fdf5dbed768b814cf57093b700863c27a09c85a05dec5e5  demos/a03/listen/demo_pluck_position-4.wav
f664a7dff1e528326c316ba7d052a28428999a9ba74fca7d1b26a15b9b8b3ce4  demos/a03/listen/GAINS.json
631c331cdd2b5fb6791c17538d69e9e928a71064710cfde888ac9ebfafe9444a  pairs/pair_10_A.wav
b94315966e75afd7ad347e7dd3699345764615717b3994c68ca265c7b3bbd05d  pairs/pair_10_B.wav
f04eb6d701aab1e7aaed489ba4b18fb321b21b26e89b6967d7ece457d37514a3  pairs/pair_11_A.wav
06c4ca96844cd338b8335b4a69eaaf96ed932a62218fad0832565cad49c3311b  pairs/pair_11_B.wav
7589a54dbd2b5a5525bef32ac0bfefaca712bbc52d66bde90c2761c096e5997b  pairs/pair_12_A.wav
06dabdf7c7a08ad8983ed84617c1625ef928872b2c43deca319ad7307bade390  pairs/pair_12_B.wav
4c1fe157bcb34ff9582d32eb8b8b2720a0ae4e3a2bff780dca585c4e26e3d0a1  pairs/pair_1_A.wav
a352aeaf991d9f8d7a2ad0e22b9fd0a13720b74c03a7015f1e0fb6333d87ccf1  pairs/pair_1_B.wav
78e02d72c7188dbe98c1a0133c107a5b6b7e72adb0c3b00ff1272c43d9665b3e  pairs/pair_2_A.wav
bdf2e730040b1c4424f2e8df847f86892ba8c974e3b5af934666842a5f8d4358  pairs/pair_2_B.wav
027e22353271dba6387d530ef1f0a7ba3d1033c2a08daf4a6cf530005c0cc11f  pairs/pair_3_A.wav
c329046b17ccdeefb23c19cbd702c0e9ef485a04f8169b7928d7f1fa80b990db  pairs/pair_3_B.wav
a299a407eb19dcb0a9189438288e59cd169c53c8465400aa14a906bf81602a5d  pairs/pair_4_A.wav
2620548290299248703c11e5a65de5c2640ef5e31d78dca24b5a7ea38b3773e6  pairs/pair_4_B.wav
6b96cb107d50b4f22135b3ee3282e5aec60c1abc4611117e4e4fe1ad0314e19a  pairs/pair_5_A.wav
9275f53992ee3967f911556babe01ebe1280b64974f3a0c25e011a59fea5171f  pairs/pair_5_B.wav
d7db3564a457555fb950309e63eefa4670aab1b3ace3151500d823bd6418dd57  pairs/pair_6_A.wav
c71904724bcc985cbcf1c6b1e78dca331f1a8affd5a9c79deb40e0ed27d132fb  pairs/pair_6_B.wav
14c80ccdbcab0b97172a0f8c1180c0bffd35a857a7a523683d30bfb8701c92c3  pairs/pair_7_A.wav
0dfebe2db277c2eb81c12706d71ad3841c55004b5cd21be3822dfe47e46fd891  pairs/pair_7_B.wav
c7daf7d5ed61b9abe98965061221d389661488c8efd365fee0acf2b34d4e3548  pairs/pair_8_A.wav
7cdd88d5c1a802f157ea7bfacc9f0e4839b3b675b323ce24a54353d3a81b33b8  pairs/pair_8_B.wav
a186fcc47f460bf520c0c76ae3b31c8696c49e694a0d86679cc2d2ff1f00d5bb  pairs/pair_9_A.wav
ffabb7133cf1826353af4c7fa002e650329322be7894cc75afd30d1835ef05cf  pairs/pair_9_B.wav
```
