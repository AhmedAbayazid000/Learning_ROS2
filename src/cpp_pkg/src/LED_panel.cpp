#include "rclcpp/rclcpp.hpp"
#include "my_robot_interfaces/srv/set_led.hpp"
#include "my_robot_interfaces/msg/led_panel_state.hpp"


using namespace std::placeholders;

class LedPanelNode : public rclcpp::Node {
public:
//Constructor
LedPanelNode() : Node ("set_led_server")
{
   server_= this->create_service<my_robot_interfaces::srv::SetLed>(
    //Service name 
    "Set_Led", 
    std::bind(&LedPanelNode::callbackledpanel, this,_1, _2));
    RCLCPP_INFO(this->get_logger(), "Service set LED has started.");
    publisher_= this->create_publisher<my_robot_interfaces::msg::LedPanelState>("led_panel_state", 10);
}
private:

    void callbackledpanelstate()
    {
        auto msg = my_robot_interfaces::msg::LedPanelState();
        msg.led_state[led_num] = true;
        RCLCPP_INFO(this->get_logger(), "LED States: %d %d %d", (int)msg.led_state[0], (int)msg.led_state[1], (int)msg.led_state[2]);
        publisher_->publish(msg);
    }
    
    //you get the request and make the response in the callback function
    void callbackledpanel(const my_robot_interfaces::srv::SetLed::Request::SharedPtr request,
                            const my_robot_interfaces::srv::SetLed::Response::SharedPtr response)
    {
        // Implementation for setting LED state
        request->led_number = 2;
        led_num = request->led_number;
        request->state=true;
        response -> success = true;
    }
    
    int led_num; 
    rclcpp::Service<my_robot_interfaces::srv::SetLed>::SharedPtr server_;
    rclcpp::Publisher<my_robot_interfaces::msg::LedPanelState>::SharedPtr publisher_;
};



int main (int argc, char **argv){
    rclcpp::init(argc,argv);   
    auto node = std::make_shared<LedPanelNode>();
    rclcpp::spin(node);
    rclcpp::shutdown();
    return 0;
}