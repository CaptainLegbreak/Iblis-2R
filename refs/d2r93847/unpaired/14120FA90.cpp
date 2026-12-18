// 0x000000014120FA90  controller
// D2R-only (controller targeting): whether one of the eight controller slots (a blz::array of 24-byte entries at
// 0x142886F10) is in state 3; an index past 7 reads as state 9.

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

struct D2ControllerStateStrc
{
    int nField00;                                    // +0x00
    int nState;                                      // +0x04
    unsigned char _unk0x08[0x10];
};

struct D2ControllerStateArray
{
    D2ControllerStateStrc aStates[8];

    __forceinline D2ControllerStateStrc& operator[](Size n)
    {
        if (!(n < 8))
        {
            if ([&](...) -> bool
            {
#line 155 "package_cache\\blz\\3.11.4\\include\\blz\\array.h"
                static D2DetailedAssertSite site = { __FILE__, __LINE__, "n", "Assertion Failed", "BC_ASSERT: n < N" };
                const Size nSize = 8;
                return D2_ReportSizeComparison(&site, &n, &nSize);
            }())
                __debugbreak();
        }
        return aStates[n];
    }
};

extern D2ControllerStateArray g_0000000142886F10;   // 0x0000000142886F10

// 0x000000014120FA90
bool sub_000000014120FA90(char nSlot)
{
    const int nState = static_cast<unsigned char>(nSlot) <= 7 ? g_0000000142886F10[nSlot].nState : 9;
    return nState == 3;
}
