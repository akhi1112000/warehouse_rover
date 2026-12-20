# Odometry drift: wheel odometry vs EKF

## Goal
Measure how far the robot's position estimate drifts from the truth during a full mission,
before and after fusing wheel odometry with the IMU using `robot_localization`.

## Setup
- Ground truth: Gazebo `OdometryPublisher` plugin on `/ground_truth` (50 Hz).
- Before: `/diff_drive_controller/odom` (wheel encoders only).
- After: `/odom` from `ekf_node`. It takes forward and sideways speed from the wheels,
  and turning speed (yaw rate) from the IMU gyroscope.
- `tools/drift_logger.py` records the estimate and the ground truth every 0.5 s,
  `tools/plot_drift.py` draws the path and the error over time.
- Mission: home → rack_2 → loading station → home.

## Results

| | Wheel odometry | EKF |
|---|---|---|
| Max position error | 0.62 m | 0.089 m |
| Final position error | 0.176 m | 0.056 m |
| Mission driving time | ~165 s | ~60 s |

### Wheel odometry only
![Wheel odometry drift](../tools/drift_odom.png)

### EKF (wheels + IMU)
![EKF drift](../tools/drift_ekf.png)

## What happened
- With wheels only, the robot's heading was off by about 4° after turning in place at the rack
  (the wheels slip a little when spinning). That small angle grew into 0.62 m of error
  over the 9 m drive to the loading station. The orange path is the true path, rotated.
- The IMU gyroscope measures turning directly and does not care about wheel slip,
  so the EKF keeps the heading right and the error stays under 9 cm.
- The mission also became about 3x faster. Before the EKF, nothing was publishing on `/odom`,
  but Nav2's `controller_server` was listening there for the robot's current speed.
  The MPPI controller was planning without knowing how fast the robot was moving.

## Limitations
- The simulated IMU has no noise, so the improvement on a real robot would be smaller.
- One run each. The first EKF run stopped 0.36 m before home
  (`Optimizer fail to compute path`); the second run completed the full mission.
  The drift numbers above come from the first run, which still covered the rack and loading legs.

## Reproduce
    ros2 launch rover_mission bringup.launch.py
    cd tools && python3 drift_logger.py /odom drift_ekf.csv
    python3 plot_drift.py drift_ekf.csv