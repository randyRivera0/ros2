import rclpy
from rclpy.node import Node

class HelloNode(Node):
    def __init__(self):
        super().__init__('hello_python_node')
        self.timer = self.create_timer(1.0, self.saludar)

    def saludar(self):
        self.get_logger().info('Hello Randy')

def main(args=None):
    rclpy.init(args=args)
    nodo = HelloNode()
    try:
        rclpy.spin(nodo)
    except KeyboardInterrupt:
        pass
    finally:
        nodo.destroy_node()
        if rclpy.ok():
            rclpy.shutdown()

if __name__ == '__main__':
    main()
