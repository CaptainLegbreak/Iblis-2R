// iblis: std:c++17
// The heap step of std::sort over 64-byte, 16-aligned records ordered by a plain comparison function.
#include <algorithm>

struct alignas(16) Record_140774CC0
{
    float aValues[16];
};
using Less_140774CC0 = bool (*)(const Record_140774CC0&, const Record_140774CC0&);

// 0x0000000140774CC0
template void std::_Pop_heap_hole_by_index<Record_140774CC0*, Record_140774CC0, Less_140774CC0>(Record_140774CC0*, long long, long long, Record_140774CC0&&, Less_140774CC0);
