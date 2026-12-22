#include <algorithm>

struct Buf;
void sub_0000000141022850(Buf* b);   // 0x0000000141022850

struct Source_14101E3F0
{
    void* pA;                               // 0x00
    void* pB;                               // 0x08
    int* pValues;                           // 0x10
    unsigned int nValues;                   // 0x18
};
bool sub_0000000141024BD0(Buf* pDest, const Source_14101E3F0* pSource, void* p3, int n4, int n5, int nMin, int nMax, int n8, int nValue, void* p9);   // 0x0000000141024BD0

__forceinline int Min_14101E3F0(int a, int b) { return a < b ? a : b; }
__forceinline int Max_14101E3F0(int a, int b) { return a > b ? a : b; }
__forceinline int NotNegative_14101E3F0(int n) { return n < 0 ? 0 : n; }

// Fills pDest from the source's entry nIndex over the range between nFirst and nLast (never negative); without one,
// or when that fails, fills it with the default.
// 0x000000014101E3F0
void sub_000000014101E3F0(Buf* pDest, const Source_14101E3F0* pSource, void* p3, int n4, int n5, int nFirst, int nLast, unsigned int nIndex, void* p9)
{
    if (pSource && pSource->pA && pSource->pB && nIndex < pSource->nValues)
    {
        int a = nFirst, nValue = pSource->pValues[nIndex], b = nLast;
        nFirst = a;
        nLast = b;
        int nMin = nLast >= nFirst ? nFirst : nLast;
        nMin = nMin < 0 ? 0 : nMin;
        int nMax = nFirst <= nLast ? nLast : nFirst;
        nMax = nMax < 0 ? 0 : nMax;
        if (sub_0000000141024BD0(pDest, pSource, p3, n4, n5, nMin, nMax, 0, nValue, p9))
            return;
    }
    return sub_0000000141022850(pDest);
}
