import rclpy
from rclpy.node import Node
from geometry_msgs.msg import Twist

class myclass(Node):
    def __init__(self):
        super().__init__('turtle_driver_node')
        self.mypublisher = self.create_publisher(Twist, '/turtle1/cmd_vel', 10)
        self.timer = self.create_timer(0.5, self.callback_publisher)

    def callback_publisher(self):
        msg = Twist()
        msg.linear.x = 2.0
        msg.angular.z = 1.0
        self.mypublisher.publish(msg)
        self.get_logger().info(f'Publicando: Linear_vx: {msg.linear.x}, Angular_wz:{msg.linear.z}')

def main():
    rclpy.init()
    mynode = myclass()
    rclpy.spin(mynode)
    mynode.destroy_node()
    rclpy.shutdown()
