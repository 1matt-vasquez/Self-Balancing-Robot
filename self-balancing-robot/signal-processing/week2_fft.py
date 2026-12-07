"""Week 2 (30 Nov - 6 Dec) - Frequency domain: FFT the noisy sine.

Builds on Week 1's signal: a 5 Hz sine with Gaussian noise, sampled at
50 Hz. Plots the time signal, its FFT magnitude and phase, and a second
example that mirrors the balancing robot: slow gyro drift (low frequency)
plus fast accelerometer vibration (high frequency) on top of the tilt
signal, so you can see in the spectrum why the two need different filters.

Run:  python week2_fft.py
Saves: week2_fft.png
Needs: NumPy, matplotlib. No hardware.
"""
import numpy as np
import matplotlib.pyplot as plt

rng = np.random.default_rng(0)
fs = 50.0            # sampling rate, Hz (same as Week 1's good sampling)
f0 = 5.0             # signal frequency, Hz
t = np.arange(0, 1, 1 / fs)
x = np.sin(2 * np.pi * f0 * t) + rng.normal(0, 0.15, t.size)

# --- FFT, magnitude and phase ---
# rfft: only the non-negative frequencies, which is all a real signal needs.
X = np.fft.rfft(x)
freqs = np.fft.rfftfreq(t.size, d=1 / fs)
mag = np.abs(X) / t.size          # scale so a pure sine reads ~0.5 at its peak
phase = np.angle(X)               # radians, -pi to pi
peak_i = int(np.argmax(mag[1:]) + 1)  # skip the DC (0 Hz) bin
print(f"Peak frequency: {freqs[peak_i]:.1f} Hz "
      f"(true {f0} Hz), magnitude {mag[peak_i]:.3f}, "
      f"phase {phase[peak_i]:.2f} rad")
print(f"DC (0 Hz) magnitude: {mag[0]:.3f} "
      f"(~0 for a zero-mean sine + noise)")

# --- Robot-flavoured example: drift + vibration ---
# Tilt signal at 1 Hz, plus slow gyro drift at 0.2 Hz and fast accel
# vibration at 20 Hz. In the spectrum they sit in separate places,
# which is exactly why Week 3 can low-pass one and high-pass the other.
t2 = np.arange(0, 5, 1 / fs)  # 5 s so 0.2 Hz completes exactly 1 cycle:
# whole-cycle signals avoid spectral leakage, so each magnitude reads
# ~half its amplitude (0.15 / 0.5 / 0.1) instead of leaking into neighbours.
tilt = np.sin(2 * np.pi * 1.0 * t2)
drift = 0.3 * np.sin(2 * np.pi * 0.2 * t2)        # gyro drift: low frequency
vibration = 0.2 * np.sin(2 * np.pi * 20.0 * t2)   # accel vibration: high frequency
y = tilt + drift + vibration
Y = np.fft.rfft(y)
freqs2 = np.fft.rfftfreq(t2.size, d=1 / fs)
mag2 = np.abs(Y) / t2.size
for target in (0.2, 1.0, 20.0):
    i = int(np.argmin(np.abs(freqs2 - target)))
    print(f"Robot example - {target:.1f} Hz component magnitude: {mag2[i]:.3f}")

fig, axes = plt.subplots(3, 1, figsize=(8, 8), sharex=False)
axes[0].plot(t, x)
axes[0].set_title("Noisy 5 Hz sine, sampled at 50 Hz (from Week 1)")
axes[0].set_xlabel("time (s)")
axes[1].stem(freqs, mag, basefmt=" ")
axes[1].set_title("FFT magnitude - peak at 5 Hz, noise spread everywhere")
axes[1].set_xlabel("frequency (Hz)")
axes[1].set_xlim(0, 25)
axes[2].stem(freqs, phase, basefmt=" ")
axes[2].set_title("FFT phase (radians) - noisy where magnitude is small")
axes[2].set_xlabel("frequency (Hz)")
axes[2].set_xlim(0, 25)
plt.tight_layout()
plt.savefig("week2_fft.png")
print("Saved week2_fft.png")
print("Week 2 deliverable: FFT plot labelling gyro drift as low-frequency "
      "and accel vibration as high-frequency - see the printed magnitudes.")
