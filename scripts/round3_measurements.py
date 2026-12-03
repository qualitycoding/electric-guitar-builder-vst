#!/usr/bin/env python3
"""S-110: reference-vs-candidate differences on the written pairs (medians over 12; pairs/KEY.b64 decoded for analysis only)."""
import base64, json, numpy as np, soundfile as sf
from scipy.signal import butter, sosfiltfilt
fs = 44100
key = [l.split()[1] for l in base64.b64decode(open('pairs/KEY.b64').read()).decode().split('\n') if l.startswith('pair_')]
notes = json.load(open('/tmp/egb_p2_notes.json'))
def env(x): return sosfiltfilt(butter(2, 100, 'low', fs=fs, output='sos'), np.abs(x))
def share(x, t0, t1, f):
    s = x[int(t0 * fs):int(t1 * fs)]; sp = np.abs(np.fft.rfft(s * np.hanning(len(s)))) ** 2; fr = np.fft.rfftfreq(len(s), 1 / fs)
    return 10 * np.log10(sp[fr >= f].sum() / sp.sum() + 1e-12)
def lev(x, f0, h, t0, w=0.1):
    i = int(t0 * fs); seg = x[i:i + int(w * fs)] * np.hanning(int(w * fs)); N = 8192
    sp = np.abs(np.fft.rfft(seg, N)); fr = np.fft.rfftfreq(N, 1 / fs); m = (fr > h * f0 * .98) & (fr < h * f0 * 1.02)
    return 20 * np.log10(sp[m].max() + 1e-12)
def mod(x, f0, h):
    t = np.arange(0.10, 0.80, 0.025); L = np.array([lev(x, f0, h, s) for s in t]); return (L - np.polyval(np.polyfit(t, L, 2), t)).std()
def prof(x, f0):
    L = np.array([lev(x, f0, h, 0.1, 0.2) for h in range(1, 7)]); return L - L.max()
def attack_ms(x):
    e = env(x[:int(.3 * fs)]); p = e.max(); return 1000 * (np.argmax(e >= .9 * p) - np.argmax(e >= .1 * p)) / fs, 1000 * np.argmax(e) / fs, e[0] / p
rows = []
for i, k in enumerate(key, 1):
    r, _ = sf.read(f'pairs/pair_{i}_{k}.wav'); c, _ = sf.read(f'pairs/pair_{i}_{"B" if k == "A" else "A"}.wav'); f0 = 440 * 2 ** ((notes[i - 1]['midi'] - 69) / 12)
    row = []
    for x in (r, c):
        a10, pk, e0 = attack_ms(x)
        row.append([a10, pk, e0, share(x, 0, .05, 2000), share(x, .2, .7, 2000), share(x, .2, .7, 5000), mod(x, f0, 2), mod(x, f0, 3)] + list(prof(x, f0)))
    rows.append(row)
a = np.array(rows)
names = ['10-90% attack time, ms', 'envelope peak after clip start, ms', 'envelope at clip start / peak', 'energy above 2 kHz, share of 0-50 ms, dB',
         'energy above 2 kHz, share of 0.2-0.7 s, dB', 'energy above 5 kHz, share of 0.2-0.7 s, dB', 'harmonic 2 level modulation, dB', 'harmonic 3 level modulation, dB'] + [f'harmonic {h} level re strongest (0.1-0.3 s), dB' for h in range(1, 7)]
out = ['# Round 5 measurements on the written pairs (S-112, D-045)', '', 'Medians over the 12 pairs; "worse" counts pairs where the candidate is further from zero-difference than... see column.', '',
       '| Measure | Reference | Candidate | Candidate higher in |', '|---|---|---|---|']
for j, n in enumerate(names):
    out.append('| %s | %.2f | %.2f | %d/12 |' % (n, np.median(a[:, 0, j]), np.median(a[:, 1, j]), (a[:, 1, j] > a[:, 0, j]).sum()))
def prof(x):
    e = np.array([np.sqrt(np.mean(x[int(t * fs):int((t + .001) * fs)] ** 2)) for t in np.arange(0, .04, .001)]); ref = np.sqrt(np.mean(x[int(.02 * fs):int(.04 * fs)] ** 2)); return 20 * np.log10(e / ref + 1e-6)
PR = []; PC = []
for i, k in enumerate(key, 1):
    r, _ = sf.read(f'pairs/pair_{i}_{k}.wav'); c, _ = sf.read(f'pairs/pair_{i}_{"B" if k == "A" else "A"}.wav'); PR.append(prof(r)); PC.append(prof(c))
PR = np.median(PR, axis=0); PC = np.median(PC, axis=0)
out += ['', '## 1 ms RMS profile re the 20-40 ms level (dB, medians; candidate note starts at 5 ms)', '', '| ms | ' + ' | '.join(str(t) for t in range(0, 24, 2)) + ' |', '|---|' + '---|' * 12,
        '| reference | ' + ' | '.join('%.0f' % PR[t] for t in range(0, 24, 2)) + ' |', '| candidate | ' + ' | '.join('%.0f' % PC[t] for t in range(0, 24, 2)) + ' |']
open('reports/a07_round5_measurements.md', 'w').write('\n'.join(out) + '\n'); print('\n'.join(out[4:]))
