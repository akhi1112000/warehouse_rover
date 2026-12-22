#include <gtest/gtest.h>
#include "rover_mission/shelf_utils.hpp"

TEST(ToLower, MakesCapitalLettersSmall)
{
    EXPECT_EQ(rover_mision::to_lower("RACK_3"), "rack_3");
}

