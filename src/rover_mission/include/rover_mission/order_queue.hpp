#pragma once
#include <string>
#include <vector>
#include <algorithm>



namespace rover_mision{
    struct Order
    {
        std::string shelf;
        int priority;
    };

    inline std::vector<Order> sort_oders(std::vector<Order> orders)
    {
        std::stable_sort(orders.begin(),orders.end(),[](const Order & a , const Order & b)
    {
        return a.priority > b.priority ; 
    });
    return orders;
    }
    
}