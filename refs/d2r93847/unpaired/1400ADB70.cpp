// blz::vector<T>::operator[] for a 0x30-byte element, out of line (vector.h line 459 size assert).
#include "D2Assert.h"

struct D2DetailedAssertSite
{
    const char* szFile;
    int nLine;
    const char* szExpression;
    const char* szTitle;
    const char* szDetails;
};

bool D2_ReportSizeComparison(D2DetailedAssertSite* pSite, const unsigned long long* pIndex, const unsigned long long* pSize); // 0x0000000140075BF0

struct sub_00000001400ADB70_Element
{
    char _unk0x00[0x30];
};

// blz::vector<sub_00000001400ADB70_Element>, as much of it as this needs
struct sub_00000001400ADB70_Vector
{
    sub_00000001400ADB70_Element* pData;               // +0x00
    unsigned long long nSize;                          // +0x08

    sub_00000001400ADB70_Element& operator[](unsigned long long n);
};

// 0x00000001400ADB70
sub_00000001400ADB70_Element& sub_00000001400ADB70_Vector::operator[](unsigned long long n)
{
    if (!(n < nSize))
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
