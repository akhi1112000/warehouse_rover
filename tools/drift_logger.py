import rclpy
import math
from rclpy.node import Node
from nav_msgs.msg import Odometry


class DriftLogger(Node):
    def __init__(self):
        super().__init__('drift_logger')
        self.odom = None
        self.truth = None
        self.create_subscription(Odometry, '/diff_drive_controller/odom', self.on_odom, 10)
        self.create_subscription(Odometry, '/ground_truth', self.on_truth, 10)
        self.t = 0.0
        self.file = open('drift_odom.csv', 'w')
        self.file.write('t,odom_x,odom_y,truth_x,truth_y,error\n')
        self.create_timer(0.5, self.save_row)

    def on_odom(self, msg):
        self.odom = msg.pose.pose.position

    def on_truth(self, msg):
        self.truth = msg.pose.pose.position
        self.t = msg.header.stamp.sec + msg.header.stamp.nanosec * 1e-9

    def save_row(self):
        if self.odom is None or self.truth is None:
            return
        tx = self.truth.x + 3.0
        ty = self.truth.y + 3.0
        error = math.hypot(self.odom.x - tx, self.odom.y - ty)
        self.file.write(f'{self.t:.1f},{self.odom.x:.3f},{self.odom.y:.3f},{tx:.3f},{ty:.3f},{error:.3f}\n')
        self.file.flush()

def main():
    rclpy.init()
    node = DriftLogger()
    try:
        rclpy.spin(node)
    except KeyboardInterrupt:
        pass
    node.file.close()


if __name__ == '__main__':
    main()