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

    RoomDictionary t(3);
    t.put(2, "Two"); t.put(5, "Five"); t.put(8, "Eight");
    check("3 buckets: bucketCount 3, size 3", t.bucketCount() == 3 && t.size() == 3);
    check("3 buckets: erase middle key 5", t.erase(5) && t.size() == 2);
    check("3 buckets: 2 and 8 remain", is(t.find(2), "Two") && is(t.find(8), "Eight"));
    check("3 buckets: 5 gone", !t.find(5).has_value());
    check("3 buckets: bucketCount still 3", t.bucketCount() == 3);

    RoomDictionary z;
    check("key 0: put true", z.put(0, "Zero"));
    check("key 0: find", is(z.find(0), "Zero"));
    check("empty value: put true", z.put(14, ""));
    auto ev = z.find(14);
    check("empty value: found, not nullopt", ev.has_value() && ev->empty());
    check("empty value: absent key differs", !z.find(21).has_value());
    check("key 0 and 14 coexist (same bucket), size 2", z.size() == 2);

    RoomDictionary one(1);
    bool p1 = one.put(1, "A"), p2 = one.put(2, "B"), p3 = one.put(3, "C");
    check("own: 1 bucket, three puts true, size 3", p1 && p2 && p3 && one.size() == 3);
    check("own: erase first in chain", one.erase(1) && one.size() == 2);
    check("own: 2 and 3 remain", is(one.find(2), "B") && is(one.find(3), "C"));
    check("own: 1 can be reinserted", one.put(1, "D") && is(one.find(1), "D") && one.size() == 3);

    RoomDictionary x, y;
    x.put(1, "X");
    check("own: objects independent", !y.find(1).has_value() && y.size() == 0 && x.size() == 1);

    std::cout << (total - failures) << "/" << total << " passed\n";
    return failures == 0 ? 0 : 1;
}
