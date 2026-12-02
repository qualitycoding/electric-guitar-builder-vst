#!/usr/bin/env python3
"""D-043: fit one candidate configuration (existing parameters only) to the P2 reference tone on P2 notes that are NOT in the
12 pair notes. Metric per note: mean |early harmonic profile h1..h6 re strongest harmonic| + |HF share above 2 kHz| (dB),
averaged over the sampled notes. Usage: fit_p2_config.py  (needs EGB_REF_CACHE, build/egb_demo)."""
import itertools, json, os, subprocess, sys
import numpy as np, soundfile as sf, mido
fs_out = 44100
cache = os.environ['EGB_REF_CACHE']
def notes(path):
    mid = mido.MidiFile(path); out = []
    for tr in mid.tracks[1:]:
        t = 0; act = {}
        for m in tr:
            t += m.time; sec = mido.tick2second(t, mid.ticks_per_beat, 1000000)
            if m.type == 'note_on' and m.velocity > 0: act[m.note] = (sec, m.velocity)
            elif m.type in ('note_off', 'note_on') and m.note in act:
                s, v = act.pop(m.note); out.append({'midi': m.note, 'start': s, 'velocity': v, 'string': tr.name})
    return sorted(out, key=lambda n: n['start'])
x, fs = sf.read(f'{cache}/P2/audio/directinput/directinput_allsinglenotes.wav'); x = x if x.ndim == 1 else x.mean(axis=1)
allnotes = notes(f'{cache}/P2/midi/midi_allsinglenotes.mid')
pair = json.load(open('/tmp/egb_p2_notes.json')); pair_starts = {round(n['start'], 3) for n in pair}
pool = [n for n in allnotes if round(n['start'], 3) not in pair_starts and n['string'] in 'eBGDAE' and 40 <= n['midi'] <= 88 and n['start'] > 0.2 and n['velocity'] >= 40 and int((n['start'] + 1.2) * fs) < len(x)]
sample = pool[::max(1, len(pool) // 30)][:30]
def lev(y, f, sr, h, t0=.1, t1=.3):
    seg = y[int(t0 * sr):int(t1 * sr)] * np.hanning(int((t1 - t0) * sr)); N = 16384
    sp = np.abs(np.fft.rfft(seg, N)); fr = np.fft.rfftfreq(N, 1 / sr); m = (fr > h * f * .985) & (fr < h * f * 1.015)
    return 20 * np.log10(sp[m].max() + 1e-12) if m.any() else -200
def prof(y, f, sr):
    L = np.array([lev(y, f, sr, h) for h in range(1, 7)]); return L - L.max()
def hf(y, sr, f=2000):
    s = y[int(.2 * sr):int(.7 * sr)]; sp = np.abs(np.fft.rfft(s * np.hanning(len(s)))) ** 2; fr = np.fft.rfftfreq(len(s), 1 / sr)
    return 10 * np.log10(sp[fr >= f].sum() / sp.sum() + 1e-12)
ref = []
for n in sample:
    s = int((n['start'] - 0.03) * fs); y = x[s:s + int(1.2 * fs)]
    f = 440 * 2 ** ((n['midi'] - 69) / 12); ref.append((prof(y, f, fs), hf(y, fs)))
ch = {'e': 1, 'B': 2, 'G': 3, 'D': 4, 'A': 5, 'E': 6}
def cfg_args(c):
    a = []
    for p in range(3):
        a += [f'pickup_{p+1}_type={c["type"]}', f'pickup_{p+1}_enabled={1 if p in c["on"] else 0}']
    a += [f'pickup_1_from_bridge_mm={c["pos"][0]}', f'pickup_2_from_bridge_mm={c["pos"][1]}', f'pickup_3_from_bridge_mm={c["pos"][2]}',
          f'pickup_combination={c["comb"]}', f'cable_capacitance_pf={c["cable"]}', f'pickup_pot_kohm={c["pot"]}']
    return a
grid = []
for typ in (0, 1, 2):
    for on in ((0,), (1,), (2,), (0, 1), (1, 2), (0, 1, 2)):
        for comb in ((0, 1) if len(on) > 1 else (0,)):
            for cable in (600, 2000):
                grid.append({'type': typ, 'on': on, 'comb': comb, 'cable': cable, 'pot': 0, 'pos': (25, 65, 120)})
results = []
os.makedirs('/tmp/fit', exist_ok=True)
for c in grid:
    d = []
    for n, (rp, rh) in zip(sample, ref):
        open('/tmp/fit/e.txt', 'w').write(f"0.000000 note_on {n['midi']} {n['velocity']} {ch[n['string']]}\n1.4 note_off {n['midi']} 0 {ch[n['string']]}\n")
        subprocess.run(['./build/egb_demo', '/tmp/fit/e.txt', '/tmp/fit/c.wav'] + cfg_args(c), check=True)
        y, sr = sf.read('/tmp/fit/c.wav'); f = 440 * 2 ** ((n['midi'] - 69) / 12)
        d.append(np.mean(np.abs(prof(y, f, sr) - rp)) + abs(hf(y, sr) - rh))
    results.append((float(np.mean(d)), c)); print('%.1f' % results[-1][0], c, flush=True)
results.sort(key=lambda r: r[0])
json.dump([{'score': s, 'config': c} for s, c in results[:10]], open('reports/a04_p2_config_fit.json', 'w'), indent=1)
print('BEST', results[0])
