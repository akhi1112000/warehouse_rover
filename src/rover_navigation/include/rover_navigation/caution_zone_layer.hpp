#pragma once

#include "nav2_costmap_2d/layer.hpp"
#include "nav2_costmap_2d/layered_costmap.hpp"

namespace rover_navigation
{
    class CautionZoneLayer:public nav2_costmap_2d::Layer
    {
        public:
        void onInitialize() override;
        void updateBounds(double robot_x, double robot_y, double robot_yaw,
                          double * min_x, double * min_y,
                          double * max_x, double * max_y) override;
        void updateCosts(nav2_costmap_2d::Costmap2D & master_grid,
                         int min_i, int min_j, int max_i, int max_j   ) override;

        void reset() override{}

        bool isClearable() override{return false;}

        private:
        double zone_x_;
        double zone_y_;

        double radius_;
        unsigned char cost_;

        

    };
    
} // namespace rover_navigation
