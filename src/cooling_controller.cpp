#include "rclcpp/rclcpp.hpp"
#include "std_msgs/msg/float64.hpp"
#include "std_msgs/msg/bool.hpp"

class CoolingController : public rclcpp::Node{
    private:
    rclcpp::Subscription<std_msgs::msg::Float64>::SharedPtr sub_;
    rclcpp::Publisher<std_msgs::msg::Bool>::SharedPtr pub_;

    //Callback function
    void controllerCallback(const std_msgs::msg::Float64::SharedPtr msg){
        auto fan_cmd = std_msgs::msg::Bool();

        if(msg->data > 90){
            fan_cmd.data = true;
            RCLCPP_WARN(get_logger(),"Temperature is %.1f C, Above the 90 C limit. Fan : On", msg->data);
        }else{
            fan_cmd.data = false;
            RCLCPP_INFO(get_logger(),"Temperature is %.1f C, Below the 90 C limit. Fan : Off", msg->data);

        }
        pub_->publish(fan_cmd);

    }

    public: 
    CoolingController() : rclcpp::Node("cooling_controller"){
        pub_ = this->create_publisher<std_msgs::msg::Bool>("cooling_fan",10);

        sub_ = this->create_subscription<std_msgs::msg::Float64>(
            "engine_temp",
            10,
            [this](const std_msgs::msg::Float64::SharedPtr msg){
                controllerCallback(msg);
            }
        );
    }

};

int main(int argc, char** argv){
    rclcpp::init(argc, argv);

    auto node = std::make_shared<CoolingController>();

    rclcpp::spin(node);
    rclcpp::shutdown();
    return 0;

}