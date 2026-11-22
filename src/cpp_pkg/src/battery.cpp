#include "rclcpp/rclcpp.hpp"
#include "my_robot_interfaces/srv/set_led.hpp"

using namespace std::chrono_literals;
using namespace std::placeholders;

class BatteryNode : public rclcpp::Node {
public:
//Constructor
BatteryNode() : Node ("battery_node")
{
    client_= this->create_client<my_robot_interfaces::srv::SetLed>("set_led");
    timer_ = this->create_wall_timer(5s, std::bind(&BatteryNode::callsetledstate, this));

}
void callsetledstate(){
    //wait for the service for 1 second --- server not ready? Warn and skip. The timer retries in 5s (no blocking loop).
        if (!client_->wait_for_service(1s))
        {
            RCLCPP_WARN(this->get_logger(), "Waiting for the server");
            return;
        }
    //create the request
    auto request = std::make_shared<my_robot_interfaces::srv::SetLed::Request>();
    battery_state = !battery_state;// Toggle the battery state
    request->led_number = 2;
    request->state = !battery_state; // Set the state to the opposite of the current battery state
    //send the request to the server and get the response
    client_->async_send_request(request,std::bind(&BatteryNode::callbackCallbattery,this,_1));
    }
private:    
//callback function to handle the response 
    void callbackCallbattery(rclcpp::Client<my_robot_interfaces::srv::SetLed>::SharedFuture future)
    {
        auto response = future.get();
        RCLCPP_INFO(this->get_logger(), "Response: %d", (int)response->success);
    }
    bool battery_state = false;
    rclcpp::TimerBase::SharedPtr timer_;
    rclcpp::Client<my_robot_interfaces::srv::SetLed>::SharedPtr client_;
};



int main (int argc, char **argv){
    rclcpp::init(argc,argv);   
    auto node = std::make_shared<BatteryNode>();
    rclcpp::spin(node);
    rclcpp::shutdown();
    return 0;
}