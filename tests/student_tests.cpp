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

int main() {
    RoomDictionary d;
    check("new: size 0, 7 buckets", d.size() == 0 && d.bucketCount() == 7);
    bool a = d.put(10, "Library"), b = d.put(17, "Tutoring"),
         c = d.put(11, "Cafeteria"), e = d.put(24, "Computer Lab");
    check("seq: four puts return true", a && b && c && e);
    check("seq: size 4", d.size() == 4);
    check("seq: find 17 Tutoring", is(d.find(17), "Tutoring"));
    check("seq: find 31 absent, size 4", !d.find(31).has_value() && d.size() == 4);
    check("seq: update 17 returns false", d.put(17, "Math Center") == false);
    check("seq: 17 is Math Center, size 4", is(d.find(17), "Math Center") && d.size() == 4);
    check("seq: erase 17 true, size 3", d.erase(17) && d.size() == 3);
    check("seq: find 17 absent", !d.find(17).has_value());
    check("seq: 10 and 24 survive", is(d.find(10), "Library") && is(d.find(24), "Computer Lab"));
    check("seq: erase 17 again false, size 3", !d.erase(17) && d.size() == 3);
    check("seq: put 17 Advising true, size 4", d.put(17, "Advising") && d.size() == 4);
    check("seq: find 17 Advising", is(d.find(17), "Advising"));
    check("seq: 11 untouched", is(d.find(11), "Cafeteria"));

    RoomDictionary empty;
    check("empty: size 0", empty.size() == 0);
    check("empty: find missing", !empty.find(5).has_value());
    check("empty: erase missing false, size 0", !empty.erase(5) && empty.size() == 0);

   
}
