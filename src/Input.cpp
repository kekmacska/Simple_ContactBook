#include "Formatting.hpp"
#include "Validators.hpp"
#include "Database.hpp"
#include <iostream>
#include <string>
#include <optional>
#include <print>

using namespace std;

// Only used internally by this file.
namespace
{
    optional<string> readOptional(
        const string& prompt,
        const char* validator,
        const string& errorMessage
    ) {
        string value;

        while (1) {
            print("{}", prompt);
            getline(cin, value);

            if (value.empty()) {
                return nullopt;
            }

            if (Validators::matches(value, validator)) {
                return value;
            }

            print("{}{}{}\n",
                Formatting::RED,
                errorMessage,
                Formatting::RESET
            );
        }
    }
}

bool addContact(Database& database)
{
    Contact newContact;

    bool validName = false;

    while (!validName) {
        print("Enter name:\t");

        if (!getline(cin, newContact.name)) {
            if (cin.eof()) return false;
            cin.clear();
            continue;
        }

        validName = Validators::matches(
            newContact.name,
            Validators::name
        );

        if (!validName) {
            print("{}Enter a valid name{}\n",
                Formatting::RED,
                Formatting::RESET
            );
        }
    }

    bool validPhone = false;

    while (!validPhone) {
        print("Enter phone number:\t");

        if (!getline(cin, newContact.phone)) {
            if (cin.eof()) return false;
            cin.clear();
            continue;
        }

        validPhone = Validators::matches(
            newContact.phone,
            Validators::phone
        );

        if (!validPhone) {
            print("{}Enter a valid phone number{}\n",
                Formatting::RED,
                Formatting::RESET
            );
        }
    }

    // Optional fields
    newContact.email = readOptional(
        "Enter email (press Enter to skip):\t",
        Validators::email,
        "Enter a valid email address"
    );

    if (cin.eof()) return false;

    newContact.address = readOptional(
        "Enter address (press Enter to skip):\t",
        Validators::address,
        "Enter a valid home or post address"
    );

    if (cin.eof()) return false;

    newContact.birthday = readOptional(
        "Enter birthday (press Enter to skip):\t",
        Validators::birthday,
        "Enter a valid birthday"
    );

    if (cin.eof()) return false;

    string notes;

    print("Notes (press Enter to skip):\t");

    if (!getline(cin, notes)) return false;

    if (!notes.empty()) {
        newContact.notes = notes;
    }

    return database.addContact(newContact);
}

bool confirmDeletion(const string& identifier) {
    print("Are you sure that you want to delete contact {}? y/n:\t\n",identifier);

    string answer;
    if(!getline(cin, answer)) {
        return false;
    }

    return answer=="y"||answer=="Y"||answer=="yes"||"YES";
}