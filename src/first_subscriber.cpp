#include "rclcpp/rclcpp.hpp"
#include "std_msgs/msg/string.hpp"

class ChatterListener : public rclcpp::Node{
    private:
    rclcpp::Subscription<std_msgs::msg::String>::SharedPtr subscription_;
    int msg_count = 0;

    void chatterCallback (const std_msgs::msg::String::SharedPtr msg){
        RCLCPP_INFO(this->get_logger(),"Message #%d received: '%s'", msg_count, msg->data.c_str());
        msg_count++;
    }

    public:
    ChatterListener() : rclcpp::Node("chatter_listener"){
        subscription_ = this->create_subscription<std_msgs::msg::String>(
            "chatter", 10,
            [this](const std_msgs::msg::String::SharedPtr msg){
                chatterCallback(msg);
            }
        );
    }
};

int main(int argc, char** argv){
    rclcpp::init(argc, argv);
    auto node = std::make_shared<ChatterListener>();

    rclcpp::spin(node);
    rclcpp::shutdown();
    return 0;
}