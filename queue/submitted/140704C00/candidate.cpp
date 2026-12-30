// iblis: std:c++17
// std::sort's partition step over 64-byte values with a comparison function.
#include <algorithm>
#include <xmmintrin.h>

// A 64-byte, 16-byte-aligned value (four SSE rows).
struct Matrix_140705160
{
    __m128 aRows[4];
};
using Less_140705160 = bool (*)(const Matrix_140705160& tLeft, const Matrix_140705160& tRight);

template<> void std::_Med3_unchecked<Matrix_140705160*, Less_140705160>(Matrix_140705160*, Matrix_140705160*, Matrix_140705160*, Less_140705160);   // 0x0000000140705160

// 0x0000000140704C00
template std::pair<Matrix_140705160*, Matrix_140705160*> std::_Partition_by_median_guess_unchecked<Matrix_140705160*, Less_140705160>(Matrix_140705160*, Matrix_140705160*, Less_140705160);
