#include "rclcpp/rclcpp.hpp"
#include "my_robot_interfaces/srv/set_led.hpp"
#include "my_robot_interfaces/msg/led_panel_state.hpp"


using namespace std::placeholders;
using namespace std::chrono_literals;

class LedPanelNode : public rclcpp::Node {
public:
//Constructor
LedPanelNode() : Node ("set_led_server")
{
    this->declare_parameter("led_panel", std::vector<int64_t>({0, 0, 0}));
    led_panel = this->get_parameter("led_panel").as_integer_array();
   server_= this->create_service<my_robot_interfaces::srv::SetLed>(
    //Service name 
    "set_led", 
    std::bind(&LedPanelNode::callbackledpanel, this,_1, _2));
    RCLCPP_INFO(this->get_logger(), "Service set LED has started.");
    timer_=this->create_wall_timer(5s, std::bind(&LedPanelNode::callbackledpanelstate, this));
    publisher_= this->create_publisher<my_robot_interfaces::msg::LedPanelState>("led_panel_state", 10);
    RCLCPP_INFO(this->get_logger(), "Publisher led_panel_state has started.");
}
private:

    void callbackledpanelstate()
    {
        auto msg = my_robot_interfaces::msg::LedPanelState();
        msg.led_state[0] = led_panel[0];
        msg.led_state[1] = led_panel[1];
        msg.led_state[2] = led_panel[2];
        publisher_->publish(msg);
    }
    
    //you get the request and make the response in the callback function
    void callbackledpanel(const my_robot_interfaces::srv::SetLed::Request::SharedPtr request,
                            const my_robot_interfaces::srv::SetLed::Response::SharedPtr response)
    {
        // Implementation for setting LED state
        led_panel[request->led_number] = request->state;
        if (request->state != 1) {
            response->success = false;
        }
        else {
            response->success = true;
        }
    }
    
    std::vector<int64_t> led_panel;
    rclcpp::Service<my_robot_interfaces::srv::SetLed>::SharedPtr server_;
    rclcpp::Publisher<my_robot_interfaces::msg::LedPanelState>::SharedPtr publisher_;
    rclcpp::TimerBase::SharedPtr timer_;
};



int main (int argc, char **argv){
    rclcpp::init(argc,argv);   
    auto node = std::make_shared<LedPanelNode>();
    rclcpp::spin(node);
    rclcpp::shutdown();
    return 0;
}