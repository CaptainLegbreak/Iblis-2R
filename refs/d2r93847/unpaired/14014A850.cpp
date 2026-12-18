// 0x000000014014A850  Source/D2Client/Game/ControllerManager.cpp
// D2R-only (controller targeting): re-applies a key to a controller slot: looks the key up (0x140117BD0, any third
// key) and, when found, marks the slot busy (+0x44 of its 0xB8-byte entry, array.h line 155 bounds assert) while it
// releases and presses it again (0x140144AC0 with 0, then 1).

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
    unsigned char _unk0x00[0x44];
    bool bBusy;                                      // +0x44
    unsigned char _unk0x45[0x73];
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

int sub_0000000140117BD0(unsigned char nType, int nId, int nKey);   // 0x0000000140117BD0
void sub_0000000140144AC0(D2ControllerManagerStrc* pManager, unsigned int nSlot, int nHandle, bool bPressed);   // 0x0000000140144AC0

// 0x000000014014A850
void sub_000000014014A850(D2ControllerManagerStrc* pManager, unsigned int nSlot, int nId)
{
    const int nHandle = sub_0000000140117BD0(0, nId, -1);
    if (nHandle != -1)
    {
        D2ControllerSlotStrc& tSlot = pManager->tSlots[nSlot];
        tSlot.bBusy = true;
        sub_0000000140144AC0(pManager, nSlot, nHandle, false);
        sub_0000000140144AC0(pManager, nSlot, nHandle, true);
        tSlot.bBusy = false;
    }
}
