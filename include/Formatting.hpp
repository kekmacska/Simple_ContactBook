#pragma once

#include <string_view>

using namespace std;

//for error messages
struct Formatting
{
    inline static constexpr string_view RED    {"\033[1;31m"};
    inline static constexpr string_view GREEN  {"\033[1;32m"};
    inline static constexpr string_view YELLOW {"\033[1;33m"};
    inline static constexpr string_view CYAN   {"\033[1;36m"};
    inline static constexpr string_view BOLD   {"\033[1m"};
    inline static constexpr string_view RESET  {"\033[0m"};
};