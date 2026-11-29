#pragma once

#include <filesystem>
#include <sqlite3pp.h>
#include <string>

#include "Contact.hpp"

class Database
{
private:
    sqlite3pp::database db;

public:
    explicit Database(const filesystem::path& path);

    bool initialize();
    bool addContact(const Contact& contact);
    bool listContacts();
    bool deleteContactById(const int id);
    bool deleteContactByName(const string& name);

    static constexpr const string tableName = "contacts";
};