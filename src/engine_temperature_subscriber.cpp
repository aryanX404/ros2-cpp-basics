#include "rclcpp/rclcpp.hpp"
#include "std_msgs/msg/float64.hpp"

class TempMonitorSubscriber : public rclcpp::Node{
    private:
    rclcpp::Subscription<std_msgs::msg::Float64>::SharedPtr subscription_;

    void temp_callback(const std_msgs::msg::Float64::SharedPtr msg){
        RCLCPP_INFO(this->get_logger(),"Received Engine Temp: %.1f C", msg->data);
        if (msg->data >85.0){
            RCLCPP_WARN(this->get_logger(), "WARNING: Engine overheating!");

        }

    }
    public:
    TempMonitorSubscriber(): rclcpp::Node("temp_monitor_subscriber"){
        subscription_ = this->create_subscription<std_msgs::msg::Float64>(
            "engine_temp",10,
            [this](const std_msgs::msg::Float64::SharedPtr msg){
                temp_callback(msg);
            }
        );
    }


};

int main(int argc, char** argv){
    rclcpp::init(argc, argv);
    auto node = std::make_shared<TempMonitorSubscriber>();

    rclcpp::spin(node);
    rclcpp::shutdown();
    return 0;
}