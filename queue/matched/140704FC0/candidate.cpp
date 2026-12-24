// iblis: std:c++17
// The heap step of std::sort over 64-byte, 16-aligned records ordered by a plain comparison function.
#include <algorithm>

struct alignas(16) Record_140704FC0
{
    float aValues[16];
};
using Less_140704FC0 = bool (*)(const Record_140704FC0&, const Record_140704FC0&);

// 0x0000000140704FC0
template void std::_Pop_heap_hole_by_index<Record_140704FC0*, Record_140704FC0, Less_140704FC0>(Record_140704FC0*, long long, long long, Record_140704FC0&&, Less_140704FC0);
