// 0x000000014014A0E0  Source/D2Client/Game/ControllerManager.cpp
// D2R-only (controller targeting): re-sends the held inputs of all eight controller slots: for each slot, each of
// its two bindings (+0x8C with +0x94 set, +0xA0 with +0xA8 set) that has a key goes through 0x140149550 while the
// manager is active (+0x1948).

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
    unsigned char _unk0x00[0x8C];
    int nFirstKey;                                   // +0x8C
    unsigned char _unk0x90[0x4];
    bool bFirstHeld;                                 // +0x94
    unsigned char _unk0x95[0xB];
    int nSecondKey;                                  // +0xA0
    unsigned char _unk0xA4[0x4];
    bool bSecondHeld;                                // +0xA8
    unsigned char _unk0xA9[0xF];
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
    unsigned char _unk0x0000[0x1948];
    bool bActive;                                    // +0x1948
    unsigned char _unk0x1949[0x7];
    D2ControllerSlotArray tSlots;                    // +0x1950
};

void sub_0000000140149550(D2ControllerManagerStrc* pManager, int nSlot, int nKey, int nArg);   // 0x0000000140149550

// 0x000000014014A0E0
void sub_000000014014A0E0(D2ControllerManagerStrc* pManager)
{
    for (unsigned int nSlot = 0; nSlot < 8; ++nSlot)
    {
        D2ControllerSlotStrc& tSlot = pManager->tSlots[(int)nSlot];
        if (tSlot.bFirstHeld && tSlot.nFirstKey != -1 && pManager->bActive)
        {
            sub_0000000140149550(pManager, nSlot, tSlot.nFirstKey, 0);
        }

        if (tSlot.bSecondHeld && tSlot.nSecondKey != -1 && pManager->bActive)
        {
            sub_0000000140149550(pManager, nSlot, tSlot.nSecondKey, 0);
        }
    }
}
