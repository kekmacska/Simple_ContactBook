#pragma once

#include <string_view>

using namespace std;

//for error messages
struct Formatting
{
    inline static const string_view RED{"\033[1;31m"};
    inline static const string_view BOLD{"\033[1m"};
    inline static const string_view RESET{"\033[0m"}; 
};