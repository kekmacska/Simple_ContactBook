// External dependencies are tabulate (https://github.com/p-ranav/tabulate) and sqlite3pp (https://github.com/iwongu/sqlite3pp) and pcre2 (https://github.com/PCRE2Project/pcre2)
#include "include/Database.hpp"
#include "include/Formatting.hpp"
#include "include/DatabasePath.hpp"
#include "include/Input.hpp"
#include <charconv>
#include <string>
#include <filesystem>
#include <string_view>
#include <print>
#include <sqlite3pp.h>
#include <system_error>
#include <tabulate/table.hpp>
#include <tabulate/color.hpp>
#include <tabulate/font_style.hpp>

using namespace std;

// entry point
int main(int argc, char* argv[]) {
    filesystem::path path;
    string error;

    if(!databasePath(path, error)) { print(stderr,"{}\n",error); return 1; }

    Database database(path);

    if(!database.initialize()) { print(stderr,"Database initialization has failed\n"); return 1; }

    const string_view arg = argc > 1 ? argv[1] : "";

    // argument parsing
    if(arg=="help"||arg.empty()) {
        print(
            "{}{}Simple_ContactBook{} - Store and manage contacts using SQLite3\n\n"
            "{}Available commands:{}\n"
            "\t{}list{}\tLists all contacts\n"
            "\t{}add{}\tAdds a new contact\n"
            "\t{}show{}\tShows a contact by name or ID\n"
            "\t{}del{}\tDeletes a contact by name or ID\n"
            "\t{}dbpath{}\tDisplays the database path\n"
            "\t{}help{}\tShows this help message\n",
            Formatting::BOLD,
            Formatting::CYAN,
            Formatting::RESET,
            Formatting::YELLOW,
            Formatting::RESET,
            Formatting::GREEN, Formatting::RESET,
            Formatting::GREEN, Formatting::RESET,
            Formatting::GREEN, Formatting::RESET,
            Formatting::GREEN, Formatting::RESET,
            Formatting::GREEN, Formatting::RESET,
            Formatting::GREEN, Formatting::RESET
        );
        return 0;
    }

    if(arg=="list") {
        return database.listContacts()?0:1;
    } else if(arg=="dbpath") {
        print("{}\n",path.string());
        return 0;
    } else if(arg=="add") {
        return addContact(database)?0:1;
    } else if(arg=="del") {
        if(argc<4) {
            print(stderr,
                "Usage:\n"
                "\tdel --id <number>"
                "\tdel --name <string>\n"
            );
            return 1;
        }

        const string_view& option=argv[2];

        if(option=="--id") {
            int id{};
            const string_view& id_arg=argv[3];

            const auto [ptr,ec]=from_chars(id_arg.data(), id_arg.data()+id_arg.size(),id);

            if(ec!=errc{}||ptr!=id_arg.data()+id_arg.size()||id<=0) {
                print(stderr,"Invalid contact ID: {}\n",id);
                return 1;
            }

            if(!confirmDeletion("ID "+to_string(id))) {
                print("Deletion cancelled\n");
                return 0;
            }

            if(!database.deleteContactById(id)) {
                print(stderr,"Failed to delete contact by ID {}\n",id);
                return 1;
            }

            print("Contact {} deleted successfully\n",id);
            return 0;
        } else if(option=="--name") {
            const string& name=argv[3];

            if(!confirmDeletion(name)) {
                print("Deletion cancelled\n");
                return 0;
            }

            if(!database.deleteContactByName(name)) {
                print(stderr,"Failed to delete {}\n",name);
                return 1;
            }

            print("Contact {} deleted successfully\n",name);
            return 0;
        }
    } else if(arg=="show") {
        if(argc<4){
            print(stderr,
                "Usage:\n"
                "\tshow --id <number>"
                "\tshow --name <string>\n"
            );
            return 1;
        }

        const string_view& option=argv[2];

        if(option=="--id") {
            int id{};
            const string_view& id_arg=argv[3];
            const auto [ptr,ec]=from_chars(id_arg.data(),id_arg.data()+id_arg.size(),id);

            if(ec!=errc{}||ptr!=id_arg.data()+id_arg.size()||id<=0) {
                print(stderr,"Invalid contact ID: {}\n",id_arg);
                return 1;
            }

            return database.showContactById(id)?0:1;
        } else if(option=="--name") {
            const string& name=argv[3];

            return database.showContactsByName(name)?0:1;
        }
    } else {
        print(stderr,"unknown option: {}\n",arg);
        return 1;
    }

    return 0;
}