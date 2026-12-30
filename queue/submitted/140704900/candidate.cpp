// iblis: std:c++17
// std::sort over 64-byte values with a comparison function.
#include <algorithm>
#include <xmmintrin.h>

// A 64-byte, 16-byte-aligned value (four SSE rows).
struct Matrix_140705160
{
    __m128 aRows[4];
};
using Less_140705160 = bool (*)(const Matrix_140705160& tLeft, const Matrix_140705160& tRight);

// Non-original: noalias tells the compiler what the link saw, that the partition keeps none of the addresses it gets.
template<> __declspec(noalias) std::pair<Matrix_140705160*, Matrix_140705160*> std::_Partition_by_median_guess_unchecked<Matrix_140705160*, Less_140705160>(Matrix_140705160*, Matrix_140705160*, Less_140705160);   // 0x0000000140704C00
template<> void std::_Pop_heap_hole_by_index<Matrix_140705160*, Matrix_140705160, Less_140705160>(Matrix_140705160*, long long, long long, Matrix_140705160&&, Less_140705160);   // 0x0000000140704FC0

// 0x0000000140704900
template void std::_Sort_unchecked<Matrix_140705160*, Less_140705160>(Matrix_140705160*, Matrix_140705160*, long long, Less_140705160);
