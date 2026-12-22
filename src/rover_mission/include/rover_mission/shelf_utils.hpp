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
    

   


}