#include "rclcpp/rclcpp.hpp"
#include "std_msgs/msg/string.hpp"
#include <chrono>

using namespace std::chrono_literals;

class SimplePublisher : public rclcpp::Node{
    private:
    rclcpp::TimerBase::SharedPtr timer_;
    rclcpp::Publisher<std_msgs::msg::String>::SharedPtr publisher_;

    void publish_message(){
        auto message = std_msgs::msg::String();
        message.data = "Hello from ROS2 first Publisher";

        publisher_->publish(message);
        RCLCPP_INFO(this->get_logger(),"Published: '%s'",message.data.c_str());

    }

    public:
    SimplePublisher(): Node("simple_publisher"){
        publisher_ = this->create_publisher<std_msgs::msg::String>("chatter", 10);

        timer_ = this->create_wall_timer(
            1s,
            [this](){publish_message();}
        );
    }

};

int main(int argc, char** argv){
    rclcpp::init(argc, argv);
    auto node = std::make_shared<SimplePublisher>();

    rclcpp::spin(node);
    rclcpp::shutdown();
    return 0;
}