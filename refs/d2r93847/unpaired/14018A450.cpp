// 0x000000014018A450  blz::array operator[]
// D2R-only (controller targeting): blz::array<ControllerTarget12, 12>::operator[] (a 12-byte element), out of line, with the
// array.h line 155 bounds assert.

using Size = unsigned long long;

struct D2DetailedAssertSite
{
    const char* szFile;
    int nLine;
    const char* szExpression;
    const char* szTitle;
    const char* szDetails;
};

bool D2_ReportSizeComparison(D2DetailedAssertSite* pSite, const Size* pValue, const Size* pSize);   // 0x0000000140075BF0

struct ControllerTarget12
{
    unsigned char aData[12];
};

struct ControllerTarget12Array
{
    ControllerTarget12 aElements[12];

    ControllerTarget12& operator[](Size n);
};

// 0x000000014018A450
ControllerTarget12& ControllerTarget12Array::operator[](Size n)
{
    if (!(n < 12))
    {
        if ([&](...) -> bool
        {
#line 155 "package_cache\\blz\\3.11.4\\include\\blz\\array.h"
            static D2DetailedAssertSite site = { __FILE__, __LINE__, "n", "Assertion Failed", "BC_ASSERT: n < N" };
            const Size nSize = 12;
            return D2_ReportSizeComparison(&site, &n, &nSize);
        }())
            __debugbreak();
    }
    return aElements[n];
}
