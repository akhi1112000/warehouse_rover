#include "rover_mission/battery_model.hpp"
#include "rclcpp/rclcpp.hpp"
#include "nav_msgs/msg/odometry.hpp"
#include <cmath>
#include <chrono>
#include "sensor_msgs/msg/battery_state.hpp"


class BatterySim : public rclcpp::Node
{
    public:
    BatterySim():Node("battery_sim")
    {
        RCLCPP_INFO(this->get_logger(), "battery_sim started");

        location_sub_ = this->create_subscription<nav_msgs::msg::Odometry>("/odom",10,
        [this](const nav_msgs::msg::Odometry::SharedPtr  msg){on_odom(msg);});

        battery_pub_ = this->create_publisher<sensor_msgs::msg::BatteryState>("/battery_state",10);

        alarm_ = this->create_wall_timer(std::chrono::seconds(1),[this](){on_timer();});
    
    percent_per_meter_ = this->declare_parameter<double>("percent_per_meter",2.0);
    percent_per_second_ = this->declare_parameter<double>("percent_per_second",5.0);
    charger_x_ = this->declare_parameter<double>("charger_x",-2.0);
    charger_y_ = this->declare_parameter<double>("charger_y",-5.2);
    charger_radius_ = this->declare_parameter<double>("charger_radius",0.6);
        
      
    

    }

    private:

    void on_odom(const nav_msgs::msg::Odometry::SharedPtr & msg)
    {
        


        double x = msg->pose.pose.position.x;
        double y = msg->pose.pose.position.y;
        if(!is_first)
        {
        distance_ += std::hypot(x - last_x_ , y - last_y_);
        }

        last_x_ = x;
        last_y_ = y;



        // RCLCPP_INFO(this->get_logger(),"X = %.2f Y = %.2f D ----> %.2f",x,y,distance_);
         is_first = false;
    }

    void on_timer()
    {
        double moved = distance_ - last_distance ;

        sensor_msgs::msg::BatteryState msg;
        double far_charger_zone = std::hypot((last_x_ - charger_x_) , (last_y_-charger_y_));
        bool  at_charger = far_charger_zone < 0.6;
        
        if(at_charger)
        {
            level_ = rover_mision::charger_increase(1.0,level_,percent_per_second_);
            msg.power_supply_status = sensor_msgs::msg::BatteryState::POWER_SUPPLY_STATUS_CHARGING;
        }
        else
        {
            level_ = rover_mision::charger_decrease(moved,level_,percent_per_meter_);
            msg.power_supply_status = sensor_msgs::msg::BatteryState::POWER_SUPPLY_STATUS_DISCHARGING;

        }

       
        RCLCPP_INFO(this->get_logger(),
        "THE DISTANCE :%.2f M , BATTERY LEVEL : %.2f %% , FAR_CHARGER : %.2f M",distance_ ,level_,far_charger_zone);
        
       last_distance =  distance_;
       msg.percentage =level_ / 100;
       msg.header.stamp= this->now();
       msg.present = true;
       battery_pub_->publish(msg);
    }
    rclcpp::Subscription<nav_msgs::msg::Odometry>::SharedPtr location_sub_;
   
   double level_ =100;
    double percent_per_meter_ ;
     double percent_per_second_;
      double charger_x_ ;
       double charger_y_ ;
        double charger_radius_;
         double last_x_ =0;
          double last_y_ =0;
           double distance_=0;
            double last_distance=0;
             bool is_first = true;
              bool at_charger = true;
             rclcpp::Publisher<sensor_msgs::msg::BatteryState>::SharedPtr battery_pub_;
             rclcpp::TimerBase::SharedPtr alarm_;
        

};


int main(int argc,char ** argv)
{
   rclcpp::init(argc,argv);
  
   auto node = std::make_shared<BatterySim>();


  
   rclcpp::spin(node);


   rclcpp::shutdown();


   return 0;


}