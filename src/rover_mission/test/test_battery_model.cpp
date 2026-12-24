#include <gtest/gtest.h>
#include "rover_mission/battery_model.hpp"

TEST(Battery, DecreaseNormal)
{
    EXPECT_DOUBLE_EQ(rover_mision::charger_decrease(5.0, 80.0, 2.0), 70);
}

TEST(Battery, DecreaseNeverBelowZero)
{
    EXPECT_DOUBLE_EQ(rover_mision::charger_decrease(10.0, 5.0, 2.0),0);
}

TEST(Battery, IncreaseNormal)
{
    EXPECT_DOUBLE_EQ(rover_mision::charger_increase(2.0, 30.0, 5.0), 40);
}

TEST(Battery, IncreaseNeverAbove100)
{
    EXPECT_DOUBLE_EQ(rover_mision::charger_increase(1.0, 98.0, 5.0), 100);
}