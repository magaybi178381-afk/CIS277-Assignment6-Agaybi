#include <iostream>
#include <string>

#include "RoomDictionary.h"

namespace {
void show(const std::string& label, const std::optional<std::string>& v) {
    std::cout << "  " << label << ": " << (v ? *v : "(no value)") << "\n";
}
}  // namespace

int main() {
    RoomDictionary dir;
    std::cout << "Initial size: " << dir.size() << ", buckets: " << dir.bucketCount() << "\n\n";

    std::cout << "Insertions (home bucket = key % 7):\n";
    struct Room { unsigned key; const char* name; };
    const Room rooms[] = {{10, "Library"}, {17, "Tutoring"}, {11, "Cafeteria"}, {24, "Computer Lab"}};
    for (const Room& r : rooms) {
        bool added = dir.put(r.key, r.name);
        std::cout << "  put(" << r.key << ", " << r.name << ") -> " << (added ? "true" : "false")
                  << ", home bucket " << r.key % dir.bucketCount() << "\n";
    }
    std::cout << "  size: " << dir.size() << "\n\n";

    std::cout << "Lookups and updates:\n";
    show("find 17", dir.find(17));
    show("find 31 (home bucket 3, absent)", dir.find(31));
    std::cout << "  put(17, Math Center) -> " << (dir.put(17, "Math Center") ? "true" : "false") << "\n";
    show("find 17", dir.find(17));
    std::cout << "  size: " << dir.size() << "\n\n";

    std::cout << "Erase 17:\n";
    std::cout << "  erase(17) -> " << (dir.erase(17) ? "true" : "false") << "\n";
    show("find 17", dir.find(17));
    show("find 10", dir.find(10));
    show("find 24", dir.find(24));
    std::cout << "  size: " << dir.size() << "\n";
    std::cout << "  erase(17) again -> " << (dir.erase(17) ? "true" : "false") << "\n";
    std::cout << "  size: " << dir.size() << "\n\n";

    std::cout << "Reinsert 17:\n";
    std::cout << "  put(17, Advising) -> " << (dir.put(17, "Advising") ? "true" : "false") << "\n";
    show("find 17", dir.find(17));
    std::cout << "  size: " << dir.size() << "\n";
    return 0;
}
