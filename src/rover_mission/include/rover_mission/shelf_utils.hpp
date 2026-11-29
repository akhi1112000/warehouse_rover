#pragma once
#include <string>
#include <cctype>


namespace rover_mision
{
    inline std::string to_lower(std::string word)
    {
        for (size_t i = 0; i < word.size(); i++)
        {
            word[i] = std::tolower(word[i]);

        }
        return word;
        
    }
    constexpr double SHELF_X = 2.55;
    constexpr double FIRST_SHELF_Y = -1.30;
    constexpr double SHELF_SPACING = 2.15;

    inline double shelf_y(const std::string & name)
{
    int number = std::stoi(name.substr(5));
    double shelf_center = FIRST_SHELF_Y + (number - 1) * SHELF_SPACING;
    return shelf_center - SHELF_SPACING / 2;
}


}