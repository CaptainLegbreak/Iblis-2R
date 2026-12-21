// iblis: std:c++17
#include <xmmintrin.h>
#include <utility>

// A 64-byte, 16-byte-aligned value (four SSE rows).
struct Matrix_140774E60
{
    __m128 aRows[4];
};

typedef bool (*Less_140774E60)(const Matrix_140774E60& tLeft, const Matrix_140774E60& tRight);

// Sorts three values in place by the comparison (the standard library's median-of-three step).
// 0x0000000140774E60
void sub_0000000140774E60(Matrix_140774E60* pFirst, Matrix_140774E60* pMid, Matrix_140774E60* pLast, Less_140774E60 pfnLess)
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
