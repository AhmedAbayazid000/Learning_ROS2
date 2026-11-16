#include "rclcpp/rclcpp.hpp"
#include "my_robot_interfaces/srv/compute_rectangle_area.hpp"

using namespace std::placeholders;

class ComputeRectangleAreaServerNode : public rclcpp::Node {
public:
//Constructor
ComputeRectangleAreaServerNode() : Node ("compute_rectangle_area_server")
{
   server_= this->create_service<my_robot_interfaces::srv::ComputeRectangleArea>(
    //Service name 
    "Rectangle_Area", 
    std::bind(&ComputeRectangleAreaServerNode::callbackrectanglearea, this,_1, _2));
    RCLCPP_INFO(this->get_logger(), "Service compute rectangle area has started.");
}
private:
    //you get the request and make the response in the callback function
    void callbackrectanglearea(const my_robot_interfaces::srv::ComputeRectangleArea::Request::SharedPtr request,
                            const my_robot_interfaces::srv::ComputeRectangleArea::Response::SharedPtr response)
    {
        response->area = 0.5 * request->length * request->width;
        RCLCPP_INFO(this->get_logger(), "(1/2) * %f * %f = %f", (float)request->length, (float)request->width, (float)response->area);

    }

    rclcpp::Service<my_robot_interfaces::srv::ComputeRectangleArea>::SharedPtr server_;

};



int main (int argc, char **argv){
    rclcpp::init(argc,argv);   
    auto node = std::make_shared<ComputeRectangleAreaServerNode>();
    rclcpp::spin(node);
    rclcpp::shutdown();
    return 0;
}