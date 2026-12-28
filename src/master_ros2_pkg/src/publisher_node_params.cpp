
#include <chrono>
#include <memory>
#include <string>

#include "rclcpp/rclcpp.hpp"
#include "master_ros2_interface/msg/custom_msg.hpp"

using namespace std::chrono_literals;

class PublisherNodeParams : public rclcpp::Node
{
public:
    PublisherNodeParams()
        : Node("publisher_node_params")
    {
        // Declarar parámetros con valores iniciales
        this->declare_parameter<std::string>(
            "custom_string", "Hello World");

        this->declare_parameter<int>(
            "custom_number", 42);

        publisher_ = this->create_publisher<
            master_ros2_interface::msg::CustomMsg>(
                "custom_topic", 10);

        timer_ = this->create_wall_timer(
            1000ms,
            std::bind(
                &PublisherNodeParams::publish_message,
                this));

        RCLCPP_INFO(
            this->get_logger(),
            "Publisher with parameters started.");
    }

private:
    void publish_message()
    {
        std::string custom_string_param;
        int custom_number_param;

        // Leer parámetros actuales
        this->get_parameter(
            "custom_string", custom_string_param);

        this->get_parameter(
            "custom_number", custom_number_param);

        auto message =
            master_ros2_interface::msg::CustomMsg();

        message.data = custom_string_param;
        message.number = custom_number_param;

        publisher_->publish(message);

        RCLCPP_INFO(
            this->get_logger(),
            "Publishing: '%s' - %d",
            message.data.c_str(),
            message.number);

        // Restablecer los valores predeterminados
        this->set_parameter(
            rclcpp::Parameter(
                "custom_string", "Hello World"));

        this->set_parameter(
            rclcpp::Parameter(
                "custom_number", 42));
    }

    rclcpp::Publisher<
        master_ros2_interface::msg::CustomMsg
    >::SharedPtr publisher_;

    rclcpp::TimerBase::SharedPtr timer_;
};

int main(int argc, char **argv)
{
    rclcpp::init(argc, argv);

    auto node =
        std::make_shared<PublisherNodeParams>();

    rclcpp::spin(node);

    rclcpp::shutdown();

    return 0;
}
