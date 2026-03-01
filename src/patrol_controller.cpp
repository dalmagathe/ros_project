#include "rclcpp/rclcpp.hpp"
#include "geometry_msgs/msg/point.hpp"
#include "ros_project/msg/patrol_status.hpp"
#include "ros_project/srv/toggle_pause.hpp"

using std::placeholders::_1;
using std::placeholders::_2;

class PatrolController : public rclcpp::Node 
{
    public:
        PatrolController():Node("patrol_controller")
        {

            // Accepted tolerance as a parameter that the user can change
            tolerance_ = declare_parameter("tolerance",0.2);

            // Get the requested position through subscription to waypoints
            wp_sub_ = create_subscription<geometry_msgs::msg::Point>("/waypoints", 10, std::bind(&PatrolController::wp_save,this,_1));

            // Get the real position through subscription to robot_position
            pos_sub_ = create_subscription<geometry_msgs::msg::Point>("/robot_position", rclcpp::QoS(10).best_effort(), std::bind(&PatrolController::pos_cb,this,_1));

            // Create a publisher through target_point to send new cmd to the robot
            target_pub_ = create_publisher<geometry_msgs::msg::Point>("/target_point",10);

            // Create a publisher to send the current status - only for user inforation
            status_pub_ = create_publisher<ros_project::msg::PatrolStatus>("/patrol_status",10);

            // Create the service to toggle pause
            srv_ = create_service<ros_project::srv::TogglePause>("/toggle_pause", std::bind(&PatrolController::srv_stop_ctrl,this,_1,_2));
        }

    private:
        // Get the new requested position and save it
        void wp_save(const geometry_msgs::msg::Point::SharedPtr msg)
        {
            waypoints_.push_back(*msg);
        }

        // Compute the command to send to the robot
        void pos_cb(const geometry_msgs::msg::Point::SharedPtr msg)
        {
            pos_ = *msg;

            // User request through srv to pause
            if(paused_ || waypoints_.empty()) return;

            auto target = waypoints_.front();
            double dx = target.x - pos_.x;
            double dy = target.y - pos_.y;
            double distance = std::hypot(dx, dy);

            // Tolerance update
            this->get_parameter("tolerance", tolerance_);

            // Check distance against tolerance
            if(distance < tolerance_)
            {
                RCLCPP_INFO(this->get_logger(), "Target reached (dist: %.2f). Stopping robot.", distance);

                // The target is erased
                waypoints_.erase(waypoints_.begin());

                // Send actual position to stop robot mvt
                target_pub_->publish(pos_); 
            }
            else
            {
                // Continue mvt
                target_pub_->publish(target);
                RCLCPP_INFO(this->get_logger(), "Go to: (%.2f, %.2f) - Remaining distance: %.2f", target.x, target.y, distance);
            }

            publish_status(target);
        }

        // Publish the current status only to display information to the user
        void publish_status(const geometry_msgs::msg::Point & t)
        {
            ros_project::msg::PatrolStatus s;
            s.moving = !paused_;
            s.x = pos_.x;
            s.y = pos_.y;
            s.current_target = std::to_string(t.x)+","+std::to_string(t.y);
            status_pub_->publish(s);
        }

        // Service callback to pause or resumed the controller
        void srv_stop_ctrl( const std::shared_ptr<ros_project::srv::TogglePause::Request> req, std::shared_ptr<ros_project::srv::TogglePause::Response> res)
        {
            paused_ = req->pause;
            res->success = true;
            res->message = paused_ ? "Paused" : "Resumed";
        }

        double tolerance_;
        bool paused_=false;

        geometry_msgs::msg::Point pos_;
        std::vector<geometry_msgs::msg::Point> waypoints_;

        rclcpp::Subscription<geometry_msgs::msg::Point>::SharedPtr wp_sub_;
        rclcpp::Subscription<geometry_msgs::msg::Point>::SharedPtr pos_sub_;
        rclcpp::Publisher<geometry_msgs::msg::Point>::SharedPtr target_pub_;
        rclcpp::Publisher<ros_project::msg::PatrolStatus>::SharedPtr status_pub_;
        rclcpp::Service<ros_project::srv::TogglePause>::SharedPtr srv_;
};

int main(int argc,char** argv){
    rclcpp::init(argc,argv);
    rclcpp::spin(std::make_shared<PatrolController>());
    rclcpp::shutdown();
}