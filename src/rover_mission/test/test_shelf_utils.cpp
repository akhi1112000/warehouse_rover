#include <gtest/gtest.h>
#include "rover_mission/shelf_utils.hpp"

TEST(ToLower, MakesCapitalLettersSmall)
{
    EXPECT_EQ(rover_mision::to_lower("RACK_3"), "rack_3");
}

TEST(ShelfY, Rack3Position)
{
    EXPECT_NEAR(rover_mision::shelf_y("rack_3"), 1.925, 0.0001);
}