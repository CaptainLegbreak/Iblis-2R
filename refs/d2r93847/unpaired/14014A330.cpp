// 0x000000014014A330  Source/D2Client/Game/ControllerManager.cpp
// D2R-only (controller targeting): sets the int at +0x4C of one of the controller manager's eight 0xB8-byte slots
// (a blz::array at +0x1950, array.h line 155 bounds assert).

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

struct D2ControllerSlotStrc
{
    unsigned char _unk0x00[0x28];
    int nValue28;                                    // +0x28
    unsigned char _unk0x2C[0x20];
    int nValue4C;                                    // +0x4C
    unsigned char _unk0x50[0x68];
};

struct D2ControllerSlotArray
{
    D2ControllerSlotStrc aSlots[8];

    __forceinline D2ControllerSlotStrc& operator[](Size n)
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
        return aSlots[n];
    }
};

struct D2ControllerManagerStrc
{
    unsigned char _unk0x0000[0x1950];
    D2ControllerSlotArray tSlots;                    // +0x1950
};

// 0x000000014014A330
void sub_000000014014A330(D2ControllerManagerStrc* pManager, unsigned int nSlot, int nValue)
{
    pManager->tSlots[nSlot].nValue4C = nValue;
}
