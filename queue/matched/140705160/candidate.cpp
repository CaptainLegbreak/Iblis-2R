// iblis: std:c++17
#include <xmmintrin.h>
#include <utility>

// A 64-byte, 16-byte-aligned value (four SSE rows).
struct Matrix_140705160
{
    __m128 aRows[4];
};

typedef bool (*Less_140705160)(const Matrix_140705160& tLeft, const Matrix_140705160& tRight);

// Sorts three values in place by the comparison (the standard library's median-of-three step).
// 0x0000000140705160
void sub_0000000140705160(Matrix_140705160* pFirst, Matrix_140705160* pMid, Matrix_140705160* pLast, Less_140705160 pfnLess)
{
    if (pfnLess(*pMid, *pFirst))
        std::iter_swap(pMid, pFirst);
    if (pfnLess(*pLast, *pMid))
    {
        std::iter_swap(pLast, pMid);
        if (pfnLess(*pMid, *pFirst))
            std::iter_swap(pMid, pFirst);
    }
}
