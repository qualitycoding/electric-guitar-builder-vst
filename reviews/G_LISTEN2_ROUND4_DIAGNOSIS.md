# G-LISTEN-2 round 4: diagnosis from the listener's words

Listener: 11/12 correct; "almost indistinguishable. The giveaway is the attack. The ones I picked sound like a pluck."
Measurements on the 12 round-4 pairs (reference vs candidate, medians; `pairs/KEY.b64` decoded for analysis only).

## Time-resolved level and high-frequency share
| Window (ms from clip start) | Energy above 2 kHz, share, ref / cand (dB) | Level, ref / cand (dBFS) |
|---|---|---|
| 0-10 | -25.6 / -28.9 | -43.9 / -23.9 |
| 10-20 | -28.5 / -38.0 | -18.9 / -17.4 |
| 20-40 | -30.2 / -39.0 | -17.1 / -17.6 |
| 40-80 | -30.8 / -42.3 | -17.7 / -18.2 |
| 80-160 | -33.0 / -46.3 | -18.8 / -19.4 |
| 160-300 | -37.7 / -45.5 | -20.8 / -21.4 |

## 1 ms RMS profile re the 20-40 ms level (dB; the candidate note starts at 5 ms, the reference clip starts 5 ms before its detected onset)
| ms | 0 | 2 | 4 | 6 | 8 | 10 | 12 | 14 | 16 |
|---|---|---|---|---|---|---|---|---|---|
| reference | -31.0 | -29.4 | -26.9 | -27.6 | -26.1 | -20.5 | -23.0 | +0.2 | +0.3 |
| candidate | silent | silent | silent | -5.5 | -1.9 | -0.3 | +0.2 | +0.4 | -0.3 |
P1 calibration notes (40, onset-aligned, velocity >= 100): 0 ms -38, 2 -36, 4 -36, 6 -31, 8 -31, 10 -28, 12 -17, 14 -4, 16 -1, 18 -5, 20 +1.

## Finding
A real pluck begins with a quiet noise-like lead-in (about -30 dB re the steady level) for roughly 7-9 ms, then the string releases and the level jumps to full. The candidate began at full level at once, 20 dB louder in the first 10 ms, and had less high-frequency share in the following 100 ms. This is the "attack" cue. D-045 adds a pick-contact precursor.
