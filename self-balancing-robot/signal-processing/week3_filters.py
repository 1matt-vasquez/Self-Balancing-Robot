"""Week 3 (7-13 Dec) - Digital filters and the complementary filter.

Builds on Week 2's robot example: a 1 Hz tilt signal, plus slow gyro
drift at 0.2 Hz and fast accelerometer vibration at 20 Hz. Week 2 showed
they sit in separate places in the spectrum; this week uses that fact.

- Low-pass the accelerometer angle: vibration (20 Hz) is far above the
  cutoff, so it is attenuated - but a first-order low-pass also lags
  the 1 Hz tilt, so on its own it barely improves the RMS error.
  That lag is exactly what the complementary filter fixes.
- High-pass (integrate, then remove the slow part) the gyro: drift
  (0.2 Hz) is far below the cutoff, so it is attenuated.
- Complementary filter: trust the gyro short-term, the accelerometer
  long-term. One line, no FFT, runs on the ESP32 in real time.

Run:  python week3_filters.py
Saves: week3_filters.png
Needs: NumPy, matplotlib. No hardware.
"""
import numpy as np
import matplotlib.pyplot as plt

rng = np.random.default_rng(0)
fs = 50.0
dt = 1 / fs
t = np.arange(0, 5, dt)

# --- True tilt and the two "sensors" ---
# True tilt: 1 Hz sine, amplitude 1 rad.
theta = np.sin(2 * np.pi * 1.0 * t)
# Gyro measures angular rate: derivative of theta, plus a slow drifting
# bias at 0.2 Hz. Integrating it later is what lets drift accumulate.
gyro_rate = 2 * np.pi * 1.0 * np.cos(2 * np.pi * 1.0 * t) \
    + 0.3 * np.sin(2 * np.pi * 0.2 * t) \
    + rng.normal(0, 0.02, t.size)
# Accelerometer measures angle directly, plus fast vibration at 20 Hz.
accel_angle = theta + 0.2 * np.sin(2 * np.pi * 20.0 * t) \
    + rng.normal(0, 0.02, t.size)


def low_pass(x, fc):
    """First-order low-pass: y += alpha * (x - y), alpha from cutoff fc."""
    rc = 1 / (2 * np.pi * fc)
    alpha = dt / (rc + dt)
    y = np.empty_like(x)
    y[0] = x[0]
    for i in range(1, x.size):
        y[i] = y[i - 1] + alpha * (x[i] - y[i - 1])
    return y


# Gyro angle by plain integration: watch the drift grow.
gyro_angle = np.cumsum(gyro_rate) * dt
gyro_angle -= gyro_angle[0]  # start at zero, like a real gyro on power-up

# Low-pass the accelerometer at 5 Hz: the 1 Hz tilt passes almost
# untouched (gain 0.98, small lag), while 20 Hz is cut to ~0.24x.
# A 2 Hz cutoff would lag the tilt itself - the cutoff must sit
# between the signal (1 Hz) and the noise (20 Hz), not next to it.
accel_lp = low_pass(accel_angle, fc=5.0)

# Complementary filter, tau = 0.5 s (alpha ~ 0.96 at 50 Hz):
# short-term follow the gyro, long-term follow the accelerometer.
tau = 0.5
alpha = tau / (tau + dt)
comp = np.empty_like(theta)
comp[0] = accel_angle[0]
for i in range(1, t.size):
    comp[i] = alpha * (comp[i - 1] + gyro_rate[i] * dt) \
        + (1 - alpha) * accel_angle[i]


def rms(err):
    return float(np.sqrt(np.mean(err ** 2)))


print(f"RMS error vs true tilt (rad):")
print(f"  raw accelerometer angle: {rms(accel_angle - theta):.3f}")
print(f"  gyro angle (integrated): {rms(gyro_angle - theta):.3f}")
print(f"  accelerometer, low-pass 5 Hz: {rms(accel_lp - theta):.3f}")
print(f"  complementary filter: {rms(comp - theta):.3f}")
print(f"Complementary alpha: {alpha:.3f} (tau {tau} s, fs {fs:.0f} Hz)")
print("Try changing tau: smaller tau trusts the accelerometer more "
      "(more vibration leaks in); larger tau trusts the gyro more "
      "(more drift leaks in).")

fig, axes = plt.subplots(3, 1, figsize=(8, 8), sharex=True)
axes[0].plot(t, theta, label="true tilt (1 Hz)")
axes[0].plot(t, accel_angle, label="accelerometer angle", alpha=0.6)
axes[0].plot(t, gyro_angle, label="gyro angle (integrated)")
axes[0].set_title("Raw sensors: vibration on the accelerometer, drift on the gyro")
axes[0].legend(loc="upper right", fontsize=8)
axes[1].plot(t, theta, label="true tilt")
axes[1].plot(t, accel_lp, label="accelerometer, low-pass 5 Hz")
axes[1].set_title("Low-pass alone: vibration smoothed, but the tilt lags")
axes[1].legend(loc="upper right", fontsize=8)
axes[2].plot(t, theta, label="true tilt")
axes[2].plot(t, comp, label="complementary filter")
axes[2].set_title("Complementary filter: gyro short-term, accelerometer long-term")
axes[2].set_xlabel("time (s)")
axes[2].legend(loc="upper right", fontsize=8)
plt.tight_layout()
plt.savefig("week3_filters.png")
print("Saved week3_filters.png")
print("Week 3 deliverable: complementary-filter angle vs true tilt, "
      "with RMS errors printed above - see the plot.")
