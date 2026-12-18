// 0x000000014014A230  Source/D2Client/Game/ControllerManager.cpp
// iblis: std:c++17
// D2R-only (controller targeting): releases a controller slot's two held highlights (the first as type 1, the
// second as type 0), each as 0x14014A1B0 does: release its key (0x140118D50, or 0x140117B10 when not found), then
// mark it inactive and the key unset.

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

struct ControllerHighlight
{
    int nId;                                         // +0x00
    bool bActive;                                    // +0x04
};

struct D2ControllerSlotStrc
{
    unsigned char _unk0x00[0x2C];
    ControllerHighlight tFirst;                      // +0x2C
    ControllerHighlight tSecond;                     // +0x34
    int nKey3C;                                   // +0x3C
    int nKey40;                                  // +0x40
    unsigned char _unk0x44[0x74];
};

int sub_0000000140117BD0(unsigned char nType, int nId, int nKey);   // 0x0000000140117BD0
bool sub_0000000140118D50(int nHandle, bool bArg);   // 0x0000000140118D50
bool sub_0000000140117B10(int nSkillId, unsigned char bLeft, int nOwnerGUID);   // 0x0000000140117B10

__forceinline void CONTROLLER_ReleaseHighlight(ControllerHighlight* pHighlight, int* pKey, unsigned char nType)
{
    if (pHighlight->bActive)
    {
        int nId = pHighlight->nId;
        int nHandle = sub_0000000140117BD0(nType, nId, *pKey);
        if (nHandle != -1)
        {
            sub_0000000140118D50(nHandle, false);
        }
        else
        {
            sub_0000000140117B10(nId, nType, *pKey);
        }

        pHighlight->bActive = false;
        *pKey = -1;
    }
}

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

// 0x000000014014A230
void sub_000000014014A230(D2ControllerManagerStrc* pManager, unsigned int nSlot)
{
    D2ControllerSlotStrc& tSlot = pManager->tSlots[nSlot];
    CONTROLLER_ReleaseHighlight(&tSlot.tFirst, &tSlot.nKey3C, 1);
    CONTROLLER_ReleaseHighlight(&tSlot.tSecond, &tSlot.nKey40, 0);
}
