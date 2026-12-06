#include "rclcpp/rclcpp.hpp"
#include "example_interfaces/msg/int32.hpp"
#include "rclcpp/parameter.hpp"
 
using namespace std::chrono_literals;
using namespace std::placeholders;

class Number_Publisher : public rclcpp::Node 
{
public:
    Number_Publisher() : Node("number_publisher")
    {
        this->declare_parameter("number", 2);
        this->declare_parameter("timer_period", 1.0);
        number_=this->get_parameter("number").as_int();
        param_callback_handle_ = this->add_post_set_parameters_callback(
            std::bind(&Number_Publisher::parametersCallback, this, _1));
        double timer_period_=this->get_parameter("timer_period").as_double();
        //This line creates the publisher object. template is "create_publisher<Msg_type>("Topic_name", queue_size)". The queue size is the number of messages that can be stored in the publisher's buffer before they are sent to subscribers.
        publisher_= this->create_publisher<example_interfaces::msg::Int32>("/number", 10);
        timer_=this->create_wall_timer(std::chrono::duration<double>(timer_period_), std::bind(&Number_Publisher::publishInt, this));
        RCLCPP_INFO(this->get_logger(), "Number Publisher Node has been started");
    }

private:
    ///Create a message and send it using the publisher object.
    void publishInt()
    {
        //Creates and empty message of type std_msgs:msg:Int32
        auto msg= example_interfaces::msg::Int32();
        msg.data = number_;
        //Sends the message to the topic
        publisher_->publish(msg);
    
    }
    void parametersCallback(const std::vector<rclcpp::Parameter> & parameters)
    {
        for (const auto & param : parameters)
        {
            if (param.get_name() == "number")
            {
                number_ = param.as_int();
            } 
        }
    }
    //A pointer ot the publisher object, which will be used to publish messages
    PostSetParametersCallbackHandle::SharedPtr param_callback_handle_;
    int number_;
    rclcpp::Publisher<example_interfaces::msg::Int32>::SharedPtr publisher_;
    rclcpp::TimerBase::SharedPtr timer_;
};
 
int main(int argc, char **argv)
{
    rclcpp::init(argc, argv);
    auto node = std::make_shared<Number_Publisher>(); 
    rclcpp::spin(node);
    rclcpp::shutdown();
    return 0;
}