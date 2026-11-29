#pragma once

#include <string>
#define PCRE2_CODE_UNIT_WIDTH 8
#include <pcre2.h>

using namespace std;

struct Validators
{
    inline static const char* name = R"(^[\p{L}' -]{2,100}$)";  // extended latin
    inline static const char* phone = R"(^\+?[0-9](?:[0-9(). -]*[0-9])$)"; // global pattern, allows spaces too
    inline static const char* email = R"(^[^\s@]+@[^\s@]+\.[^\s@]+$)";
    inline static const char* address = R"(^\s*(?:[0-9]{3,10}\s*,\s*(?=[^,\d])[^,]*\s+[0-9]+\p{L}?(?:\s*,\s*[^,]+)+|[0-9]+\p{L}?\s+[^,]+|[^,\d][^,]*\s+[0-9]+\p{L}?)(?:\s*,\s*[^,]+)+\s*[,\.]?\s*$)"; //allows any common format for home and postal addresses
    inline static const char* birthday = R"(^[0-9]{4}\.(0[1-9]|1[0-2])\.(0[1-9]|[12][0-9]|3[01])$)"; //accepts and date in YYYY.MM.DD format. static, so allows ANY month (including February) up to 31 days

    static bool matches(const string& value, const char* pattern) {
        int error;
        PCRE2_SIZE offset;

        pcre2_code* regex=pcre2_compile(
            reinterpret_cast<PCRE2_SPTR>(pattern),
            PCRE2_ZERO_TERMINATED,
            PCRE2_UTF | PCRE2_UCP,
            &error, &offset, nullptr
        );

        if(!regex) { return false; }
        
        pcre2_match_data* data=pcre2_match_data_create_from_pattern(regex,nullptr);

        uint8_t result=pcre2_match(
            regex,
            reinterpret_cast<PCRE2_SPTR8>(value.c_str()),
            value.size(),0,0,data,nullptr
        );

        // free allocations
        pcre2_match_data_free(data);
        pcre2_code_free(regex);

        return result>=0;
    }
};