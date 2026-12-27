#include "rclcpp/rclcpp.hpp"

int main(int argc, char** argv){
    //start ROS
    rclcpp::init(argc, argv);    

    //create NODE
    auto node = std::make_shared<rclcpp::Node>("new_node");

    //to print something
    RCLCPP_INFO(node->get_logger(),"hello from new_node");

    //to keep node alive
    // rclcpp::spin(node);
    rclcpp::shutdown();
    return 0;
}