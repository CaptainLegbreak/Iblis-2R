// 0x000000014018A400  blz::array operator[]
// D2R-only (controller targeting): blz::array<ControllerCell12, 256>::operator[] (a 12-byte element), out of line, with the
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

struct ControllerCell12
{
    unsigned char aData[12];
};

struct ControllerCell12Array
{
    ControllerCell12 aElements[256];

    ControllerCell12& operator[](Size n);
};

// 0x000000014018A400
ControllerCell12& ControllerCell12Array::operator[](Size n)
{
    if (!(n < 256))
    {
        if ([&](...) -> bool
        {
#line 155 "package_cache\\blz\\3.11.4\\include\\blz\\array.h"
            static D2DetailedAssertSite site = { __FILE__, __LINE__, "n", "Assertion Failed", "BC_ASSERT: n < N" };
            const Size nSize = 256;
            return D2_ReportSizeComparison(&site, &n, &nSize);
        }())
            __debugbreak();
    }
    return aElements[n];
}
