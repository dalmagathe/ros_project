#include "rclcpp/rclcpp.hpp"
#include "geometry_msgs/msg/point.hpp"

using namespace std::chrono_literals;

class WaypointPublisher : public rclcpp::Node 
{
    public:
        WaypointPublisher() : Node("waypoint_publisher") 
        {
            // Declare the command as a parameter that the user can change
            user_cmd_x_ = declare_parameter("command_x",0.0);
            user_cmd_y_ = declare_parameter("command_y",0.0);

            // Create a publisher to send waypoints
            pub_ = create_publisher<geometry_msgs::msg::Point>("/waypoints", rclcpp::QoS(10).reliable().transient_local());
            // Create a timer to periodically publish waypoints
            timer_ = create_wall_timer(2s, std::bind(&WaypointPublisher::publish_point, this));
        }

    private:
        // Get the new command from user
        void publish_point() 
        {
            // Get the new command from user and send the new point cmd
            geometry_msgs::msg::Point p;
            p.x = this->get_parameter("command_x").as_double();
            p.y = this->get_parameter("command_y").as_double();

            RCLCPP_INFO(this->get_logger(), "Command: (%.2f, %.2f)", p.x, p.y);
            
            pub_->publish(p);
        }

        rclcpp::Publisher<geometry_msgs::msg::Point>::SharedPtr pub_;
        rclcpp::TimerBase::SharedPtr timer_;
        int count_ = 0;
        double user_cmd_x_, user_cmd_y_ = 0;
};

int main(int argc,char** argv){
    rclcpp::init(argc,argv);
    rclcpp::spin(std::make_shared<WaypointPublisher>());
    rclcpp::shutdown();
}