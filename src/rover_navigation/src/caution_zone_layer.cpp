#include "rover_navigation/caution_zone_layer.hpp"
#include <cmath>
#include "rclcpp/rclcpp.hpp"
#include "pluginlib/class_list_macros.hpp"
#include <algorithm>
#include "nav2_costmap_2d/cost_values.hpp"

namespace rover_navigation
{
    void CautionZoneLayer::onInitialize()
    {
        auto node = node_.lock();
        declareParameter("zone_x", rclcpp::ParameterValue(-5.8));
        node->get_parameter(name_ + ".zone_x", zone_x_);

        declareParameter("zone_y", rclcpp::ParameterValue(4.3));
        node->get_parameter(name_ + ".zone_y", zone_y_);

        declareParameter("radius", rclcpp::ParameterValue(1.2));
        node->get_parameter(name_ + ".radius" , radius_);

        declareParameter("cost", rclcpp::ParameterValue(200));
        int cost_value = 200;
        node->get_parameter(name_ + ".cost", cost_value);
        cost_ = static_cast<unsigned char>(cost_value);

        declareParameter("enabled", rclcpp::ParameterValue(true));
        node->get_parameter(name_ + ".enabled", enabled_);
        current_ = true;

    }

        void CautionZoneLayer::updateBounds(
        double /*robot_x*/, double /*robot_y*/, double /*robot_yaw*/,
        double * min_x, double * min_y, double * max_x, double * max_y)
    {
    
    if (!enabled_) 
        {
            return;
        }

        *min_x = std::min(*min_x,zone_x_ - radius_);
        *min_y = std::min(*min_y,zone_y_ - radius_);

        *max_x = std::max(*max_x,zone_x_ + radius_);
        *max_y = std::max(*max_y,zone_y_ + radius_);


    }

        void CautionZoneLayer::updateCosts(
        nav2_costmap_2d::Costmap2D & master_grid,
        int min_i, int min_j, int max_i, int max_j)
    {
        if (!enabled_) {
            return;
        }

        for (int j = min_j; j < max_j; j++)
        {
            for (int i = min_i; i < max_i; i++)
            {
                double wx,wy;
                master_grid.mapToWorld(i,j,wx,wy);
                double d =std::hypot(wx - zone_x_,wy - zone_y_);
                
                if (d > radius_)
                {
                    continue;
                }

                unsigned char c = static_cast<unsigned char>
                (cost_ * (1.0 - d / radius_));

                unsigned char old = master_grid.getCost(i,j);

                if(old == nav2_costmap_2d::NO_INFORMATION || c > old)
                {
                    master_grid.setCost(i,j,c);
                }
                
            }
            
        }
        
    }






}


PLUGINLIB_EXPORT_CLASS(rover_navigation::CautionZoneLayer , nav2_costmap_2d::Layer)