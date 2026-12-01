#include "Database.hpp"
#include <array>
#include <cstdint>
#include <cstdio>
#include <filesystem>
#include <optional>
#include <sqlite3pp.h>
#include <sstream>
#include <string>
#include <print>
#include <tabulate/table.hpp>
#include <tabulate/color.hpp>
#include <tabulate/font_style.hpp>

using namespace std;

// Private helper function, only accessible in this file.
namespace
{
    bool bindOptional(
        sqlite3pp::command& cmd,
        const uint8_t index,
        const optional<string>& value
    ) {
        const uint16_t result = value
            ? cmd.bind(index, *value, sqlite3pp::nocopy)
            : cmd.bind(index);

        return result == SQLITE_OK;
    }
}

// Constructor
Database::Database(const filesystem::path& path)
    : db(path.string().c_str())
{
}

// Initialize database
bool Database::initialize()
{
    const string createTableSQL =
        "CREATE TABLE IF NOT EXISTS \"" + string(tableName) + "\" ("
        "id INTEGER PRIMARY KEY,"
        "name TEXT NOT NULL UNIQUE,"
        "phone TEXT NOT NULL,"
        "email TEXT,"
        "address TEXT,"
        "birthday TEXT,"
        "notes TEXT"
        ");";

    return db.execute(createTableSQL.c_str()) == SQLITE_OK;
}

// Add contact
bool Database::addContact(const Contact& contact)
{
    const string insertIntoTableSQL =
        "INSERT INTO \"" + tableName + "\" "
        "(name, phone, email, address, birthday, notes) "
        "VALUES (?, ?, ?, ?, ?, ?);";

    sqlite3pp::command cmd(db, insertIntoTableSQL.c_str());

    if (
        cmd.bind(1, contact.name, sqlite3pp::nocopy) != SQLITE_OK ||
        cmd.bind(2, contact.phone, sqlite3pp::nocopy) != SQLITE_OK ||
        !bindOptional(cmd, 3, contact.email) ||
        !bindOptional(cmd, 4, contact.address) ||
        !bindOptional(cmd, 5, contact.birthday) ||
        !bindOptional(cmd, 6, contact.notes)
    ) {
        print(stderr, "Couldn't bind contact details {}\n", db.error_msg());
        return false;
    }

    if (cmd.execute() != SQLITE_OK)
    {
        print(stderr, "Couldn't save contacts {}\n", db.error_msg());
        return false;
    }

    return true;
}

// List contacts
bool Database::listContacts() {
    const string getAllContactsSQL =
        "SELECT id, name, phone, "
        "COALESCE(email, ''), "
        "COALESCE(address, ''), "
        "COALESCE(birthday, ''), "
        "COALESCE(notes, '') "
        "FROM \"" + tableName + "\" "
        "ORDER BY name;";

    sqlite3pp::query query(db, getAllContactsSQL.c_str());

    using namespace tabulate;

    Table table;

    table.add_row({
        "ID", "NAME", "PHONE", "EMAIL",
        "ADDRESS", "BIRTHDAY", "NOTES"
    });

    array<string, 7> values;
    optional<sqlite3pp::query::rows> row;
    optional<sqlite3pp::query::rows::getstream> getter;
    Table::Row_t tableRow;

    for (auto i = query.begin(); i != query.end(); ++i)
    {
        getter.reset();
        row.reset();

        row.emplace(*i);
        getter.emplace(row->getter());

        for (size_t j = 0; j < values.size(); ++j)
        {
            *getter >> values[j];
        }

        tableRow.clear();

        for (size_t k = 0; k < values.size(); ++k)
        {
            tableRow.push_back(values[k]);
        }

        table.add_row(tableRow);
    }

    table.format()
        .multi_byte_characters(true)
        .border_color(Color::cyan);

    table[0].format()
        .font_color(Color::yellow)
        .font_style({FontStyle::bold});

    // Required for colored output in tabulate when using streams.
    ostringstream ss;
    ss << termcolor::colorize;
    ss << table;

    print("{}\n", ss.str());

    return true;
}

bool Database::showContactById(const int id) {
    const string showContactByIdSQL =
        "SELECT id, name, phone, "
        "COALESCE(email, ''), "
        "COALESCE(address, ''), "
        "COALESCE(birthday, ''), "
        "COALESCE(notes, '') "
        "FROM \"" + tableName +"\" "
        "WHERE id = ? "
        "LIMIT 1;";

    sqlite3pp::query query(db,showContactByIdSQL.c_str());

    if(query.bind(1, id)!=SQLITE_OK) {
        print(stderr,"Couldn't bind contact by {} ID\n{}\n",id,db.error_msg());
        return false;
    }

    using namespace tabulate;

    Table table;

    table.add_row({
        "ID", "NAME", "PHONE", "EMAIL",
        "ADDRESS", "BIRTHDAY", "NOTES"
    });

    array<string,7> values;
    optional<sqlite3pp::query::rows> row;
    optional<sqlite3pp::query::rows::getstream> getter;
    Table::Row_t tableRow;

    auto i=query.begin();

    if(i==query.end()) {
        print("No contact found for query {}",id);
        return false;
    }

    row.emplace(*i);
    getter.emplace(row->getter());

    for(size_t j=0;j<values.size();++j) {
        *getter >> values[j];
    }

    tableRow.clear();

    for(size_t k=0;k<values.size();++k) {
        tableRow.push_back(values[k]);
    }
    table.add_row(tableRow);

    table.format()
        .multi_byte_characters(true)
        .border_color(Color::cyan);

    table[0].format()
        .font_color(Color::yellow)
        .font_style({FontStyle::bold});

    ostringstream ss;
    ss << termcolor::colorize;
    ss << table;

    print("{}\n",ss.str());

    return true;
}

bool Database::showContactsByName(const string &name) {
    const string showContactsByNameSQL =
        "SELECT id, name, phone, "
        "COALESCE(email, ''), "
        "COALESCE(address, ''), "
        "COALESCE(birthday, ''), "
        "COALESCE(notes, '') "
        "FROM \"" + tableName +"\" "
        "WHERE name = ? COLLATE NOCASE "
        "LIMIT 1;";

    sqlite3pp::query query(db,showContactsByNameSQL.c_str());

    if(query.bind(1,name,sqlite3pp::nocopy)!=SQLITE_OK) {
        print(stderr,"Couldnt't bind contact name {}\n{}\n",name,db.error_msg());
        return false;
    }

    using namespace tabulate;

    Table table;

    table.add_row({
        "ID", "NAME", "PHONE", "EMAIL",
        "ADDRESS", "BIRTHDAY", "NOTES"
    });

    array<string,7> values;
    optional<sqlite3pp::query::rows> row;
    optional<sqlite3pp::query::rows::getstream> getter;
    Table::Row_t tableRow;

    auto i=query.begin();

    if(i==query.end()) {
        print("No contact found for query {}",name);
        return false;
    }

    row.emplace(*i);
    getter.emplace(row->getter());

    for(size_t j=0;j<values.size();++j) {
        *getter >> values[j];
    }

    tableRow.clear();

    for(size_t k=0;k<values.size();++k) {
        tableRow.push_back(values[k]);
    }
    table.add_row(tableRow);

    table.format()
        .multi_byte_characters(true)
        .border_color(Color::cyan);

    table[0].format()
        .font_color(Color::yellow)
        .font_style({FontStyle::bold});

    ostringstream ss;
    ss << termcolor::colorize;
    ss << table;

    print("{}\n",ss.str());

    return true;
}

bool Database::deleteContactById(const int id) {
    const string deleteContactByIdSQL =
        "DELETE FROM \"" + tableName + "\" "
        "WHERE id = ? ;";
    
    sqlite3pp::command cmd(db,deleteContactByIdSQL.c_str());

    if(cmd.bind(1,id)!=SQLITE_OK) {
        print(stderr,"Couldn't bind contact by {} ID\n{}\n",id,db.error_msg());
        return false;
    }

    if(cmd.execute()!=SQLITE_OK) {
        print(stderr,"Couldn't delete contact by {} ID\n{}\n",id,db.error_msg());
        return false;
    }

    return true;
}

bool Database::deleteContactByName(const string &name) {
    const string deleteContactByNameSQL =
        "DELETE FROM \"" + tableName + "\" "
        "WHERE name = ? COLLATE NOCASE;";
    
    sqlite3pp::command cmd(db,deleteContactByNameSQL.c_str());

    if(cmd.bind(1,name,sqlite3pp::nocopy)!=SQLITE_OK) {
        print(stderr,"Couldnt't bind contact name {}\n{}\n",name,db.error_msg());
        return false;
    }

    if(cmd.execute()!=SQLITE_OK) {
        print(stderr,"Couldn't delete contact {}\n{}\n",name,db.error_msg());
        return false;
    }

    return true;
}