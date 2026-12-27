#include "rclcpp/rclcpp.hpp"
#include <chrono>

using namespace std::chrono_literals;

class HeartbeatNode : public rclcpp::Node {
    private:
    rclcpp::TimerBase::SharedPtr timer_;
    int pulse_count_ = 0;

    void send_pulse(){
        pulse_count_++;
        RCLCPP_INFO(this->get_logger(),"Pulse %d : System Alive!", pulse_count_);
    }

    public:
    HeartbeatNode(): Node("heartbeat_node"){
        timer_ = this->create_wall_timer(
            500ms,
            [this](){send_pulse();}
        );
    }
};

int main(int argc, char** argv){
    rclcpp::init(argc, argv);
    auto node = std::make_shared<HeartbeatNode>();

    rclcpp::spin(node);
    rclcpp::shutdown();

    return 0;
}