#include "rclcpp/rclcpp.hpp"
#include <chrono>

using namespace std::chrono_literals;

class SpeedMonitorNode : public rclcpp::Node{
    private:
    rclcpp::TimerBase::SharedPtr timer_;
    double speed_ = 0.0;

    void update_speed(){
        speed_ += 1.5;
        RCLCPP_INFO(this->get_logger(),"Current speed : %.1f m/s",speed_);
    }

    public:
    SpeedMonitorNode(): Node("speed_monitor"){
        timer_ = this->create_wall_timer(2s, [this](){update_speed();});
    }

    

};

int main(int argc, char** argv){
    rclcpp::init(argc, argv);
    auto node = std::make_shared<SpeedMonitorNode>();

    rclcpp::spin(node);
    rclcpp::shutdown();

    return 0;
}