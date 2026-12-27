#include "rclcpp_action/rclcpp_action.hpp"
#include "rclcpp/rclcpp.hpp"
#include "rover_interfaces/action/move_to_shelf.hpp"
#include <vector>
#include <thread>
#include <chrono>
#include "rover_mission/order_queue.hpp"
#include "sensor_msgs/msg/battery_state.hpp"
#include <atomic>

using Move_ToShelf = rover_interfaces::action::MoveToShelf;
using Goal_Handle = rclcpp_action::ServerGoalHandle<Move_ToShelf>;

class rover_client : public rclcpp::Node
{
    public:
    rover_client():Node("action_client")


    
    
    
    {
        rover_client_=rclcpp_action::create_client<Move_ToShelf>(this,"MyRover_action");



        sub_ = this->create_subscription<sensor_msgs::msg::BatteryState>("/battery_state",10,[this]
            (const sensor_msgs::msg::BatteryState::SharedPtr msg){on_battery(msg);});




        auto names = this->declare_parameter<std::vector<std::string>>
        ("orders",std::vector<std::string>{});

        auto prios = this->declare_parameter<std::vector<int64_t>>
        ("priorities",std::vector<int64_t>{});


        if(names.size() != prios.size())
        {
            RCLCPP_WARN(this->get_logger(),"The lenghts are not Equal !!");
            return;
        }

        std::vector<rover_mision::Order>list;
        
        for (size_t i = 0; i < prios.size(); i++)
        {
            list.push_back({names[i],static_cast<int>(prios[i])});
        }

        orders_ = rover_mision::sort_oders(list);

        for(const auto& s : orders_)
        {
            RCLCPP_INFO(this->get_logger(), "Order: %s (priority %d)", s.shelf.c_str(),s.priority);
        }
        








        if(rover_client_->wait_for_action_server(std::chrono::seconds(5)))
        {
            RCLCPP_INFO(this->get_logger(),"THE SERVER IS FOUND");
            parallel();
        }
        else
        {
            RCLCPP_ERROR(this->get_logger(),"THE SERVER IS NOT FOUND");
        }
       



       
        

    }

    private:

    bool go_to(const std::string & goal_to_go)
    {
        Move_ToShelf::Goal goal;
        goal.shelf_name = goal_to_go;

        auto goal_sender = rover_client_->async_send_goal(goal);
        auto get_goal = goal_sender.get();

        if(!get_goal)
        {
            RCLCPP_ERROR(this->get_logger(),"THE GOAL IS NOT ACCEPTED");
            return false;
        }
       
        RCLCPP_INFO(this->get_logger(),"THE GOAL IS ACCEPTED");

        auto goal_result = rover_client_->async_get_result(get_goal);
        auto get_goal_result = goal_result.get();

        if(get_goal_result.code == rclcpp_action::ResultCode::SUCCEEDED)
        {
        RCLCPP_INFO(this->get_logger(), "THE ROBOT ARRIVED !");
        return true;
        }
        else
        {
            RCLCPP_ERROR(this->get_logger(), "THE ROBOT DID NOT ARRIVE !");
            return false;
        }
    }

    void run_mision()
{
    int done = 0;
    int failed = 0;

    for (const auto& order : orders_)
    {
        RCLCPP_INFO(this->get_logger(), "=== ORDER: %s (priority %d) ===", order.shelf.c_str(), order.priority);

        if(battery_ < low_battery_)
        {
            RCLCPP_WARN(this->get_logger(), "battert is low %.0f%%", battery_.load()*100);
            go_charge();
            
        }
        if (!go_to_try(order.shelf))
        {
            RCLCPP_WARN(this->get_logger(), "ORDER %s FAILED at the shelf, skipping", order.shelf.c_str());
            failed++;
            continue;
        }

        if (!go_to_try("loading"))
        {
            RCLCPP_WARN(this->get_logger(), "ORDER %s FAILED at loading, skipping", order.shelf.c_str());
            failed++;
            continue;
        }

        RCLCPP_INFO(this->get_logger(), "THE ROVER IS UNLOADING");
        std::this_thread::sleep_for(std::chrono::seconds(3));
        done++;
    }

    RCLCPP_INFO(this->get_logger(), "ORDERS DONE: %d, FAILED: %d", done, failed);

    if (!go_to_try("home"))
    {
        RCLCPP_ERROR(this->get_logger(), "THE ROBOT DID NOT ARRIVE HOME!");
        return;
    }
    RCLCPP_INFO(this->get_logger(), "THE ROBOT ARRIVED HOME !");
}

    bool go_to_try(const std::string &goal)
    {
        if(go_to(goal) == true)
        {
            return true;
        }
        RCLCPP_WARN(this->get_logger(), "THE ROVER TRYING to get '%s'!",goal.c_str());

        return go_to(goal);


    }

 
   void on_battery( const sensor_msgs::msg::BatteryState::SharedPtr& msg)
   {

   

   battery_ = msg->percentage;
    
   RCLCPP_INFO(this->get_logger(), "THE ROVER battery_ '%.2f' %%",battery_.load()*100);

    
   }
   
    void parallel()
    {
        std::thread([this](){run_mision();}).detach();
    }

    void go_charge()
    {
        if(go_to_try("charger") == false)
        {
            RCLCPP_WARN(this->get_logger(), "THE ROVER FAILED TO GET THE CHARGER STATION ");
            return;
        }

        else
        {
        RCLCPP_INFO(this->get_logger(), "THE ROVER MANAGED TO GET THE CHARGER STATION ");
        }

        while (rclcpp::ok() && battery_ < 0.95)
        {
            std::this_thread::sleep_for(std::chrono::seconds(1));
        }
        

        
    }


    std::atomic<double> battery_ {1.0};

    rclcpp_action::Client<Move_ToShelf>::SharedPtr rover_client_;
    std::vector<rover_mision::Order> orders_;
    rclcpp::Subscription<sensor_msgs::msg::BatteryState>::SharedPtr sub_;
    double low_battery_ = 0.3;

    


};

int main(int argc,char ** argv)
{
   rclcpp::init(argc,argv);
  
   auto node = std::make_shared<rover_client>();


  
   rclcpp::spin(node);


   rclcpp::shutdown();


   return 0;


}