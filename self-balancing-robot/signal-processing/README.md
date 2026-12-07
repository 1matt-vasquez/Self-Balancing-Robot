# Signal processing

Python learning code behind the balancing: maths tools, FFT analysis, digital filtering and the complementary filter. All of it runs on synthetic data so far — the next step is feeding it real MPU-6050 data from the robot.

- Week 1: maths tools and time-domain signals.
- Week 2: FFT (`week2_fft.py`).
- Week 3: digital filters and the complementary filter (`week3_filters.py`). On synthetic data the complementary filter beat the raw accelerometer.
- Week 4: Kalman filter tilt fusion — next.
- Week 5: PID control — next.

Run with NumPy, SciPy and Matplotlib:

```
pip install numpy scipy matplotlib
python week3_filters.py
```
