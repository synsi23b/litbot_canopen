import rclpy
from rclpy.node import Node
from std_msgs.msg import Float64MultiArray

# Global variables
MIN_VALUE = -0.75
MAX_VALUE = 0.75
START_VALUE = 0.0
RATE_OF_CHANGE_SECONDS = 1.0  # Time in seconds to go from MIN_VALUE to MAX_VALUE

class SimplePublisher(Node):
    def __init__(self):
        super().__init__('simple_publisher')
        self.publisher_ = self.create_publisher(Float64MultiArray, 'position_controller/commands', 10)
        self.timer_period = 0.02  # 20 milliseconds
        self.timer = self.create_timer(self.timer_period, self.publish_message)
        self.current_value = START_VALUE
        self.direction = 1  # 1 for increasing, -1 for decreasing
        self.rate_of_change_per_step = (MAX_VALUE - MIN_VALUE) / (RATE_OF_CHANGE_SECONDS / self.timer_period)
        self.get_logger().info("Publisher node started. Sending messages every 20 ms.")

    def publish_message(self):
        global MIN_VALUE, MAX_VALUE

        # Update current value
        self.current_value += self.direction * self.rate_of_change_per_step

        # Reverse direction if limits are reached
        if self.current_value >= MAX_VALUE or self.current_value <= MIN_VALUE:
            self.direction *= -1
            self.current_value = max(min(self.current_value, MAX_VALUE), MIN_VALUE)

        # Publish the message
        msg = Float64MultiArray()
        msg.data = [self.current_value]
        self.publisher_.publish(msg)
        self.get_logger().info(f'Published: {msg.data}')

def main(args=None):
    rclpy.init(args=args)
    node = SimplePublisher()
    try:
        rclpy.spin(node)
    except KeyboardInterrupt:
        node.get_logger().info('Shutting down publisher node...')
    finally:
        node.destroy_node()
        rclpy.shutdown()

if __name__ == '__main__':
    main()
