
#pragma once

#include <filesystem>
#include <string>

using namespace std;

bool databasePath(
    filesystem::path& result,
    string& error
);