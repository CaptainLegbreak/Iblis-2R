// 0x0000000140856FB0  D2UI\src\Widget.cpp
// D2R-only (widget UI): sets a widget's position; asserts it is not fitToParent (line 317).
#include "D2Assert.h"

bool D2_ReportAssertMessage(D2AssertSite* pSite, const char* szFormat, ...);   // 0x0000000140078E50

#define D2_ASSERT_MSG(expr, msg) \
    do { if (!(expr)) { if ([](...) -> bool { \
        static D2AssertSite site = { __FILE__, __LINE__, #msg, "Assertion Failed" }; \
        return D2_ReportAssertMessage(&site, msg); }()) __debugbreak(); } } while (0)

struct D2UIPointStrc
{
    int nX;                                            // +0x00
    int nY;                                            // +0x04
};

struct D2UIWidgetStrc
{
    char _unk0x00[0x52];
    bool bFitToParent;                                 // +0x52
    char _unk0x53[0x1D];
    int nX;                                            // +0x70
    int nY;                                            // +0x74
    int nWidth;                                        // +0x78
    int nHeight;                                       // +0x7C
};

// 0x0000000140856FB0
void sub_0000000140856FB0(D2UIWidgetStrc* pWidget, const D2UIPointStrc* pPosition)
{
#line 317 "D2UI\\src\\Widget.cpp"
    D2_ASSERT_MSG(!pWidget->bFitToParent, "Setting position of a fitToParent widget would set the parent's position, this is likely unintended");
    const D2UIPointStrc tPosition = *pPosition;
    pWidget->nX = tPosition.nX;
    pWidget->nY = tPosition.nY;
}
