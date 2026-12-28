
#include <chrono>
#include <functional>
#include <memory>
#include <string>

#include "rclcpp/rclcpp.hpp"
#include "std_msgs/msg/string.hpp"

using namespace std::chrono_literals;

class RobotNewsStationNode : public rclcpp::Node
{
public:
    RobotNewsStationNode()
        : Node("robot_news_station")
    {
        robot_name_ = "Randy";

        publisher_ = this->create_publisher<std_msgs::msg::String>(
            "robot_randy", 10);

        timer_ = this->create_wall_timer(
            500ms,
            std::bind(&RobotNewsStationNode::publish_news, this));

        RCLCPP_INFO(this->get_logger(),
                    "Robot News Station has been started.");
    }

private:
    void publish_news()
    {
        auto msg = std_msgs::msg::String();

        msg.data = "Hi, this is " + robot_name_
                   + " from the robot news station.";

        publisher_->publish(msg);
    }

    std::string robot_name_;

    rclcpp::Publisher<std_msgs::msg::String>::SharedPtr publisher_;

    rclcpp::TimerBase::SharedPtr timer_;
};

int main(int argc, char **argv)
{
    rclcpp::init(argc, argv);

    auto node = std::make_shared<RobotNewsStationNode>();

    rclcpp::spin(node);

    rclcpp::shutdown();

    return 0;
}
