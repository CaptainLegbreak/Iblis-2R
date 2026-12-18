// 0x00000001408CE5E0  D2UI\src\RecyclingListWidget.cpp
// D2R-only (widget UI): RecyclingListWidget's rectangle for a list index (m_listRects, a blz::vector of rectangles at
// +0x2E8), verified in range (line 590); an empty rectangle when it is not.

using Size = unsigned long long;

struct D2DetailedAssertSite
{
    const char* szFile;
    int nLine;
    const char* szExpression;
    const char* szTitle;
    const char* szDetails;
};

bool D2_ReportDetailedAssert(D2DetailedAssertSite* pSite);   // 0x0000000140075FF0
bool D2_ReportSizeComparison(D2DetailedAssertSite* pSite, const Size* pValue, const Size* pSize);   // 0x0000000140075BF0

struct D2UIPointStrc
{
    int nX;                                            // +0x00
    int nY;                                            // +0x04

    D2UIPointStrc() = default;
    D2UIPointStrc(int nNewX, int nNewY) : nX(nNewX), nY(nNewY) {}
};

struct D2UIRectStrc
{
    D2UIPointStrc tPosition;                           // +0x00
    D2UIPointStrc tSize;                               // +0x08

    D2UIRectStrc() = default;
    D2UIRectStrc(int nX, int nY, int nWidth, int nHeight) : tPosition(nX, nY), tSize(nWidth, nHeight) {}
};

struct D2UIRectVector
{
    D2UIRectStrc* pData;                               // +0x00
    Size nSize;                                        // +0x08

    __forceinline const D2UIRectStrc& operator[](Size n) const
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

    Size size() const
    {
        return nSize;
    }
};

struct D2UIRecyclingListWidgetStrc
{
    char _unk0x000[0x2E8];
    D2UIRectVector m_listRects;                        // +0x2E8

    D2UIRectStrc GetListRect(int index) const;
};

// 0x00000001408CE5E0
D2UIRectStrc D2UIRecyclingListWidgetStrc::GetListRect(int index) const
{
    if (!(index >= 0 && index < m_listRects.size()))
    {
        if ([](...) -> bool
        {
#line 590 "D2UI\\src\\RecyclingListWidget.cpp"
            static D2DetailedAssertSite site = { __FILE__, __LINE__, "", "Verification Failed", "BC_VERIFY: index >= 0 && index < m_listRects.size()" };
            return D2_ReportDetailedAssert(&site);
        }())
            __debugbreak();
        return D2UIRectStrc(0, 0, 0, 0);
    }

    return m_listRects[index];
}
