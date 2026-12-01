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

    //CREATE
    bool addContact(const Contact& contact);

    //READ
    bool listContacts();
    bool showContactById(const int id);
    bool showContactsByName(const string& name);

    //DELETE
    bool deleteContactById(const int id);
    bool deleteContactByName(const string& name);

    static constexpr const string tableName = "contacts";
};