#pragma once
#include <algorithm>

namespace rover_mision{
    inline double charger_decrease(double distance,double level,double percent_per_meter)
    {
        
   
        
            double result =  level - (distance*percent_per_meter);
              return  std::max(0.0 , result);
        

        
    }

    inline double charger_increase(double time,double level,double percent_per_second)
    {
        
            double result =  level + (time*percent_per_second);
            return std::min(100.00,result);
         

        
    }
}
