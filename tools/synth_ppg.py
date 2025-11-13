"""Synthetic PPG waveform generator for offline testing.
Generates a CSV of time,sample with configurable heart rate, noise, and harmonics.

Usage (host):
    python synth_ppg.py --bpm 72 --seconds 10 --fs 256 --outfile ppg72.csv
"""
import argparse, math, random, csv

def gen(args):
    fs = args.fs
    dt = 1.0 / fs
    t = 0.0
    hr_hz = args.bpm / 60.0
    rows = []
    for _ in range(int(args.seconds * fs)):
        fundamental = math.sin(2*math.pi*hr_hz*t)
        harmonic2 = 0.25*math.sin(2*math.pi*2*hr_hz*t + 0.4)
        harmonic3 = 0.10*math.sin(2*math.pi*3*hr_hz*t + 1.1)
        noise = args.noise * (random.random()-0.5)
        val = 0.8*fundamental + harmonic2 + harmonic3 + noise
        rows.append((t, val))
        t += dt
    with open(args.outfile, 'w', newline='') as f:
        w = csv.writer(f)
        w.writerow(['time_s','ppg'])
        w.writerows(rows)
    print(f"Wrote {len(rows)} samples to {args.outfile}")

if __name__ == '__main__':
    ap = argparse.ArgumentParser()
    ap.add_argument('--bpm', type=float, default=72.0)
    ap.add_argument('--seconds', type=float, default=10.0)
    ap.add_argument('--fs', type=int, default=256)
    ap.add_argument('--noise', type=float, default=0.05)
    ap.add_argument('--outfile', type=str, default='ppg.csv')
    gen(ap.parse_args())
