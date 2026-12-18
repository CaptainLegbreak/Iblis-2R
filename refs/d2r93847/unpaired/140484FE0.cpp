// 0x0000000140484FE0  Source/D2Game/Game/Clients.cpp
// D2R-only client accessor: field +0x00 of the client's entry n (a blz::vector of 0x18-byte entries at +0x280), or 0
// when n is past the end. Its pair (0x140484FE0 / 0x140485070) reads the other field of the same entry.
#include "D2Assert.h"

struct D2DetailedAssertSite
{
    const char* szFile;
    int nLine;
    const char* szExpression;
    const char* szTitle;
    const char* szDetails;
};

using Size = unsigned long long;
bool D2_ReportSizeComparison(D2DetailedAssertSite* pSite, const Size* pValue, const Size* pSize);   // 0x0000000140075BF0

struct D2ClientEntryStrc
{
    void* pData;                                     // +0x00
    int nValue;                                      // +0x08
    char _unk0x0C[0xC];
};

struct D2ClientEntryVector
{
    D2ClientEntryStrc* pData;
    Size nSize;

    __forceinline const D2ClientEntryStrc& operator[](Size n) const
    {
        if (n >= nSize)
        {
            if ([&n, this](...) -> bool
            {
#line 459 "package_cache\\blz\\3.11.4\\include\\blz\\vector.h"
                static D2DetailedAssertSite site = { __FILE__, __LINE__, "n", "Assertion Failed", "BC_ASSERT: n < m_size" };
                return D2_ReportSizeComparison(&site, &n, &nSize);
            }())
                __debugbreak();
        }
        return pData[n];
    }

    Size size() const { return nSize; }
};

struct D2ClientStrc
{
    char _unk0x000[0x280];
    D2ClientEntryVector tEntries;                    // +0x280
};

// 0x0000000140484FE0
void* sub_0000000140484FE0(D2ClientStrc* pClient, Size nIndex)
{
#line 2443 "D2Game\\src\\Game\\Clients.cpp"
    D2_ASSERT(pClient);

    if (nIndex >= pClient->tEntries.size())
    {
        return 0;
    }

    return pClient->tEntries[nIndex].pData;
}
