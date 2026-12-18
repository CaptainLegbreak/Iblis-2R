// blz::string::insert(const_iterator, char) (blz string.h line 756 asserts the position): grows by one (Reserve
// 0x140076210), moves the tail up (memmove), stores the character and the terminator, and returns an iterator to
// the inserted character.
#include "D2Assert.h"

typedef unsigned long long size_t;

struct D2DetailedAssertSite
{
    const char* szFile;
    int nLine;
    const char* szExpression;
    const char* szTitle;
    const char* szDetails;
};

bool D2_ReportSizeComparison(D2DetailedAssertSite* pSite, const unsigned long long* pIndex, const unsigned long long* pSize); // 0x0000000140075BF0

// blz moves the tail with memmove; the image calls the UCRT routine the tree names memcpy (it handles overlap)
extern "C" void* __cdecl memcpy(void* pDest, const void* pSrc, size_t nSize);   // 0x00000001412D3660
extern "C" void* memset(void* pDest, int nValue, size_t nSize);
#pragma intrinsic(memset)

struct LootFilterString;
void sub_0000000140076210_Reserve(LootFilterString* pString, unsigned long long nCapacity);   // 0x0000000140076210

struct LootFilterString
{
    char* pData;                                       // +0x00
    unsigned long long nLength;                        // +0x08
    unsigned long long nCapacity;                      // +0x10

    char* insert(const char* pWhere, char c);

    __forceinline void insert(unsigned long long pos, unsigned long long n, char c)
    {
        if (!(pos <= nLength))
        {
            if ([&pos, this](...) -> bool
                {
#line 756 "package_cache\\blz\\3.11.4\\include\\blz\\string.h"
                    static D2DetailedAssertSite site = { __FILE__, __LINE__, "pos", "Assertion Failed", "BC_ASSERT: pos <= m_size" };
                    return D2_ReportSizeComparison(&site, &pos, &nLength);
                }())
                __debugbreak();
        }
        const unsigned long long nNewLength = nLength + n;
        sub_0000000140076210_Reserve(this, nNewLength);
        char* p = pData + pos;
        const unsigned long long nTail = nLength - pos;
        if (nTail)
        {
            memcpy(p + n, p, nTail);
        }
        memset(p, c, n);
        pData[nNewLength] = '\0';
        nLength = nNewLength;
    }
};

// 0x0000000140295B00
char* LootFilterString::insert(const char* pWhere, char c)
{
    const unsigned long long nOffset = pWhere - pData;
    insert(nOffset, 1, c);
    return pData + nOffset;
}
