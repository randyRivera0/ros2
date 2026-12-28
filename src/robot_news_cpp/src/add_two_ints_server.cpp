
#include <memory>
#include "rclcpp/rclcpp.hpp"
#include "example_interfaces/srv/add_two_ints.hpp"

using AddTwoInts = example_interfaces::srv::AddTwoInts;

class AddTwoIntsServer : public rclcpp::Node
{
public:
    AddTwoIntsServer()
        : Node("add_two_ints_server")
    {
        service_ = this->create_service<AddTwoInts>(
            "add_two_ints",
            [this](
                const std::shared_ptr<AddTwoInts::Request> request,
                std::shared_ptr<AddTwoInts::Response> response)
            {
                response->sum = request->a + request->b;

                RCLCPP_INFO(
                    this->get_logger(),
                    "%ld + %ld = %ld",
                    static_cast<long>(request->a),
                    static_cast<long>(request->b),
                    static_cast<long>(response->sum)
                );
            }
        );

        RCLCPP_INFO(
            this->get_logger(),
            "Add Two Ints server has been started."
        );
    }

private:
    rclcpp::Service<AddTwoInts>::SharedPtr service_;
};

int main(int argc, char **argv)
{
    rclcpp::init(argc, argv);

    auto node = std::make_shared<AddTwoIntsServer>();

    rclcpp::spin(node);

    rclcpp::shutdown();

    return 0;
}
