# Plots a drift CSV file. Written with AI assistance; measurement tool only.
import sys
import csv
import matplotlib.pyplot as plt

name = sys.argv[1]
t, ox, oy, tx, ty, err = [], [], [], [], [], []
with open(name) as f:
    for row in csv.DictReader(f):
        t.append(float(row['t']))
        ox.append(float(row['odom_x']))
        oy.append(float(row['odom_y']))
        tx.append(float(row['truth_x']))
        ty.append(float(row['truth_y']))
        err.append(float(row['error']))

fig, (left, right) = plt.subplots(1, 2, figsize=(12, 5))

left.plot(tx, ty, label='ground truth')
left.plot(ox, oy, label=name.replace('.csv', ''))
left.set_aspect('equal')
left.set_title('Path')
left.set_xlabel('x [m]')
left.set_ylabel('y [m]')
left.legend()

right.plot(t, err)
right.set_title('Position error')
right.set_xlabel('time [s]')
right.set_ylabel('error [m]')

plt.tight_layout()
plt.savefig(name.replace('.csv', '.png'))
print('max error:', max(err), ' final error:', err[-1])