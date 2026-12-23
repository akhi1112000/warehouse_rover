#include <gtest/gtest.h>
#include "rover_mission/order_queue.hpp"

TEST(SortOrders, HighestPriorityFirst)
{
    std::vector<rover_mision::Order> in = {{"rack_3", 2}, {"rack_1", 3}, {"rack_2", 2}};

    auto out = rover_mision::sort_oders(in);

    EXPECT_EQ(out[0].shelf, "rack_1");
    EXPECT_EQ(out[1].shelf, "rack_3");
    EXPECT_EQ(out[2].shelf, "rack_2");

}

