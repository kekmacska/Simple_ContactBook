#pragma once

#include <string>
#include <optional>

using namespace std;

struct Contact
{
    string name;
    string phone;
    optional<string> email;
    optional<string> address;
    optional<string> birthday;
    optional<string> notes; 
};