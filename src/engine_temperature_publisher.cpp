#include "rclcpp/rclcpp.hpp"
#include "std_msgs/msg/string.hpp"
#include "std_msgs/msg/float64.hpp"
#include <chrono>

using namespace std::chrono_literals;

class TempSensorNode : public rclcpp::Node{
    private:
    rclcpp::TimerBase::SharedPtr timer_;
    rclcpp::Publisher<std_msgs::msg::Float64>::SharedPtr publisher_;
    double temp_ = 75.0;

    void publishMessage(){
        auto message = std_msgs::msg::Float64();
        message.data = temp_;

        publisher_->publish(message);
        RCLCPP_INFO(get_logger(),"Engine Temp: %.1f C", temp_);
        temp_ += 0.5;

    }


    public:
    TempSensorNode() : rclcpp::Node("temp_sensor_node"){
        publisher_ = this->create_publisher<std_msgs::msg::Float64>("engine_temp", 10);
        timer_ = this->create_wall_timer(
            500ms,
            [this](){publishMessage();}
        );

    }


};


int main(int argc, char** argv){
    rclcpp::init(argc, argv);
    auto node = std::make_shared<TempSensorNode>();

    rclcpp::spin(node);
    rclcpp::shutdown();
    return 0;
}