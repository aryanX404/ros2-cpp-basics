#include "rclcpp/rclcpp.hpp"
#include <chrono>

using namespace std::chrono_literals;

class LaunchCountDownNode : public rclcpp::Node{
    private:
    rclcpp::TimerBase::SharedPtr timer_;
    int countdown = 10;

    void countDown(){
        if (countdown > 0){
            RCLCPP_INFO(this->get_logger(),"T-minus %d seconds...",countdown);
            countdown--;
        }else{
            RCLCPP_INFO(this->get_logger(),"Liftoff!");
            timer_->cancel();
        }
    }

    public: 
    LaunchCountDownNode() : rclcpp::Node("launch_countdown"){
        timer_ = this->create_wall_timer(
            1s,
            [this](){countDown();}
        );
    }


};



int main(int argc, char** argv){
    rclcpp::init(argc, argv);
    auto node = std::make_shared<LaunchCountDownNode>();

    rclcpp::spin(node);
    rclcpp::shutdown();
    return 0;
}