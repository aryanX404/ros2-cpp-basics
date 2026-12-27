#include "rclcpp/rclcpp.hpp"
#include <chrono>

class TimerNode: public rclcpp::Node
{
    private:
    rclcpp::TimerBase::SharedPtr timer_;
    int count_ = 0;
    void on_timer(){
        RCLCPP_INFO(this->get_logger(),"Count: %d", count_);
        count_++;
    }

    public:
    TimerNode() : Node("timer_node"){
        timer_ = this->create_wall_timer(
            std::chrono::seconds(1),
            [this]() {on_timer();}
        );
    }
};

int main(int argc, char** argv){
    rclcpp::init(argc, argv);
    auto node = std::make_shared<TimerNode>();
    rclcpp::spin(node);
    rclcpp::shutdown();

    return 0;
}