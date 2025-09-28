#!/usr/bin/env python3
import rospy
from geometry_msgs.msg import Twist
from std_msgs.msg import Float64

class PIDController:
    def __init__(self, kp, ki, kd):
        self.kp = kp
        self.ki = ki
        self.kd = kd
        self.prev_error = 0.0
        self.integral = 0.0

    def compute(self, target, current):
        error = target - current
        self.integral += error
        derivative = error - self.prev_error
        self.prev_error = error
        return self.kp * error + self.ki * self.integral + self.kd * derivative

class MotionController:
    def __init__(self):
        rospy.init_node('motion_controller')
        self.cmd_pub = rospy.Publisher('/cmd_vel', Twist, queue_size=10)

        # Subscribers for feedback
        self.linear_sub = rospy.Subscriber('/current_linear_velocity', Float64, self.linear_callback)
        self.angular_sub = rospy.Subscriber('/current_angular_velocity', Float64, self.angular_callback)

        # Target velocities
        self.target_linear = 0.5   # m/s
        self.target_angular = 0.2  # rad/s

        # Current feedback
        self.current_linear = 0.0
        self.current_angular = 0.0

        # Two PID controllers
        self.pid_linear = PIDController(kp=1.0, ki=0.01, kd=0.1)
        self.pid_angular = PIDController(kp=0.8, ki=0.02, kd=0.05)

        self.rate = rospy.Rate(10)

    def linear_callback(self, msg):
        self.current_linear = msg.data

    def angular_callback(self, msg):
        self.current_angular = msg.data

    def run(self):
        while not rospy.is_shutdown():
            linear_output = self.pid_linear.compute(self.target_linear, self.current_linear)
            angular_output = self.pid_angular.compute(self.target_angular, self.current_angular)

            twist = Twist()
            twist.linear.x = max(min(linear_output, 1.0), -1.0)
            twist.angular.z = max(min(angular_output, 1.0), -1.0)

            self.cmd_pub.publish(twist)

            rospy.loginfo(f"Linear Target: {self.target_linear:.2f}, Current: {self.current_linear:.2f}, Output: {twist.linear.x:.2f}")
            rospy.loginfo(f"Angular Target: {self.target_angular:.2f}, Current: {self.current_angular:.2f}, Output: {twist.angular.z:.2f}")

            self.rate.sleep()

if __name__ == '__main__':
    try:
        MotionController().run()
    except rospy.ROSInterruptException:
        pass