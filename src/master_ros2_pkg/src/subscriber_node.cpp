
#include <memory>

#include "rclcpp/rclcpp.hpp"
#include "master_ros2_interface/msg/custom_msg.hpp"

class SubscriberNode : public rclcpp::Node
{
public:
    SubscriberNode()
        : Node("subscriber_node")
    {
        subscription_ = this->create_subscription<
            master_ros2_interface::msg::CustomMsg>(
                "custom_topic",
                10,
                [this](
                    const master_ros2_interface::msg::CustomMsg::SharedPtr msg)
                {
                    RCLCPP_INFO(
                        this->get_logger(),
                        "Received: '%s' - %d",
                        msg->data.c_str(),
                        msg->number);
                });

        RCLCPP_INFO(
            this->get_logger(),
            "Subscriber started.");
    }

private:
    rclcpp::Subscription<
        master_ros2_interface::msg::CustomMsg
    >::SharedPtr subscription_;
};

int main(int argc, char **argv)
{
    rclcpp::init(argc, argv);

    auto node =
        std::make_shared<SubscriberNode>();

    rclcpp::spin(node);

    rclcpp::shutdown();

    return 0;
}
