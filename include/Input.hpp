
#pragma once

#include <string>
using namespace std;

class Database;

bool addContact(Database& database);
bool confirmDeletion(const string& identifier);