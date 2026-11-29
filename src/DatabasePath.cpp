#include "DatabasePath.hpp"
#include <cstdlib>
#include <system_error>

namespace
{
    constexpr const char* appName = "Simple_ContactBook";
}

bool databasePath(
    filesystem::path& result,
    string& error
) {
    namespace fs = filesystem;

    fs::path dir;

#ifdef _WIN32

    const char* base = getenv("LOCALAPPDATA");

    if (!base || !*base) {
        error = "LOCALAPPDATA is not set";
        return false;
    }

    dir = fs::path(base) / appName;

#elif defined(__APPLE__)

    const char* home = getenv("HOME");

    if (!home || !*home) {
        error = "HOME is not set";
        return false;
    }

    dir = fs::path(home) / "Library" /
          "Application Support" / appName;

#else

    const char* xdg = getenv("XDG_DATA_HOME");
    const char* home = getenv("HOME");

    if (xdg && *xdg) {
        dir = fs::path(xdg) / appName;
    }
    else if (home && *home) {
        dir = fs::path(home) / ".local" /
              "share" / appName;
    }
    else {
        error = "Neither XDG_DATA_HOME nor HOME is set";
        return false;
    }

#endif

    error_code ec;

    fs::create_directories(dir, ec);

    if (ec) {
        error = "Could not create data directory: " + ec.message();
        return false;
    }

    result = dir / "contacts.sqlite";

    return true;
}