#include <iostream>
#include <string>

#include "RoomDictionary.h"

static int failures = 0, total = 0;

static void check(const char* name, bool ok) {
    ++total;
    std::cout << (ok ? "PASS: " : "FAIL: ") << name << "\n";
    if (!ok) ++failures;
}

static bool is(const std::optional<std::string>& v, const std::string& s) {
    return v.has_value() && *v == s;
}
