// 0x00000001405D2440  D2Game\src\Ai\AiPet.cpp
// D2R-only (pets). blz::array<T, 8>::operator[] for a 0x80-byte element, out of line: asserts the index is in range
// (blz\array.h line 155, a message assert that reports n and the size), then returns the element.
#include "D2Assert.h"

// blz's message assert passes its values by reference to the reporter.
bool D2_ReportSizeComparison(D2AssertSite* pSite, const unsigned long long& nValue, const unsigned long long& nSize);   // 0x0000000140075BF0

struct AiPetArrayElement
{
    char _unk0x00[0x80];
};

struct AiPetArray
{
    AiPetArrayElement tElements[8];
};

// 0x00000001405D2440
AiPetArrayElement& sub_00000001405D2440_At(AiPetArray* pArray, unsigned long long n)
{
    if (!(n < 8))
    {
        if ([&](...) -> bool
            {
#line 155 "package_cache\\blz\\3.11.4\\include\\blz\\array.h"
                static D2AssertSite site = { __FILE__, __LINE__, "n", "Assertion Failed" };
                const unsigned long long nSize = 8;
                return D2_ReportSizeComparison(&site, n, nSize);
            }())
            __debugbreak();
    }
    return pArray->tElements[n];
}
