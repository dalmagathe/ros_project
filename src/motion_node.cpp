#include "rclcpp/rclcpp.hpp"
#include "geometry_msgs/msg/point.hpp"
#include "ros_project/srv/toggle_reset_position.hpp"

using std::placeholders::_1;
using std::placeholders::_2;
using namespace std::chrono_literals;

class MotionNode : public rclcpp::Node {
public:
    MotionNode():Node("motion_node")
    {

        // Declare speed as a parameter that the user can change
        speed_ = declare_parameter("speed",0.5);

        // Get the new target position with subscription to target_point
        sub_ = create_subscription<geometry_msgs::msg::Point>( "/target_point",10, std::bind(&MotionNode::target_cb,this,_1));

        // Publish the new simulated robot position
        pub_ = create_publisher<geometry_msgs::msg::Point>("/robot_position", rclcpp::QoS(10).best_effort());

        // And run the calculation of position every 100 ms to send it through publisher
        timer_ = create_wall_timer(100ms,std::bind(&MotionNode::update,this));

        // Create a service to reset the robot position
        srv_ = create_service<ros_project::srv::ToggleResetPosition>("/reset_pos", std::bind(&MotionNode::srv_reset_position,this,_1, _2));
    }

private:

    // Get the new position target
    void target_cb(const geometry_msgs::msg::Point::SharedPtr msg)
    {
        target_ = *msg;
    }

    // Compute the new robot position (simulation)
    void update(){
        double dx = target_.x - pos_.x;
        double dy = target_.y - pos_.y;
        RCLCPP_INFO(this->get_logger(), "-------------------------------------------------");
        RCLCPP_INFO(this->get_logger(), "robot position before: (%.2f, %.2f)", pos_.x, pos_.y);
        RCLCPP_INFO(this->get_logger(), "target: (%.2f, %.2f)", target_.x, target_.y);
        RCLCPP_INFO(this->get_logger(), "command to robot: (%.2f, %.2f)", pos_.x, pos_.y);

        pos_.x += dx * 0.1 * speed_;
        pos_.y += dy * 0.1 * speed_;

        pub_->publish(pos_);
        RCLCPP_INFO(this->get_logger(), "robot position after: (%.2f, %.2f)", pos_.x, pos_.y);
        
        
    }

    // Service callback to reset the robot position
    void srv_reset_position(const std::shared_ptr<ros_project::srv::ToggleResetPosition::Request> req, std::shared_ptr<ros_project::srv::ToggleResetPosition::Response> res)
    {
        if (req->reset)
        {
            pos_.x = 0.0;
            pos_.y = 0.0;
            res->message = "Position reset";
        }
        else
        {
            res->message = "Position not changed";
        }

        res->success = true;
    }

    double speed_;
    geometry_msgs::msg::Point pos_;
    geometry_msgs::msg::Point target_;

    rclcpp::Subscription<geometry_msgs::msg::Point>::SharedPtr sub_;
    rclcpp::Publisher<geometry_msgs::msg::Point>::SharedPtr pub_;
    rclcpp::TimerBase::SharedPtr timer_;
    rclcpp::Service<ros_project::srv::ToggleResetPosition>::SharedPtr srv_;
};

int main(int argc,char** argv){
    rclcpp::init(argc,argv);
    rclcpp::spin(std::make_shared<MotionNode>());
    rclcpp::shutdown();
}