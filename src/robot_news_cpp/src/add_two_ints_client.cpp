
#include <chrono>
#include <cstdint>
#include <memory>
#include <utility>
#include <vector>

#include "rclcpp/rclcpp.hpp"
#include "example_interfaces/srv/add_two_ints.hpp"

using namespace std::chrono_literals;
using AddTwoInts = example_interfaces::srv::AddTwoInts;

int main(int argc, char **argv)
{
    rclcpp::init(argc, argv);

    auto node = rclcpp::Node::make_shared(
        "add_two_ints_client"
    );

    auto client = node->create_client<AddTwoInts>(
        "add_two_ints"
    );

    // Esperar hasta que el servidor esté disponible
    while (rclcpp::ok() &&
           !client->wait_for_service(1s))
    {
        RCLCPP_WARN(
            node->get_logger(),
            "Waiting for Add Two Ints server..."
        );
    }

    if (!rclcpp::ok())
    {
        rclcpp::shutdown();
        return 1;
    }

    // Operaciones de la actividad anterior
    std::vector<std::pair<int64_t, int64_t>> operaciones = {
        {3, 8},
        {2, 7},
        {1, 4},
        {10, 20}
    };

    for (const auto &operacion : operaciones)
    {
        auto request = std::make_shared<AddTwoInts::Request>();

        request->a = operacion.first;
        request->b = operacion.second;

        auto future = client->async_send_request(request);

        auto status = rclcpp::spin_until_future_complete(
            node, future
        );

        if (status == rclcpp::FutureReturnCode::SUCCESS)
        {
            auto response = future.get();

            RCLCPP_INFO(
                node->get_logger(),
                "%ld + %ld = %ld",
                static_cast<long>(request->a),
                static_cast<long>(request->b),
                static_cast<long>(response->sum)
            );
        }
        else
        {
            RCLCPP_ERROR(
                node->get_logger(),
                "Error al solicitar el servicio."
            );

            rclcpp::shutdown();
            return 1;
        }
    }

    rclcpp::shutdown();

    return 0;
}
