// 0x0000000140149FA0  Source/D2Client/Game/ControllerManager.cpp
// iblis: std:c++17
// D2R-only (controller targeting): resets a controller slot (one of the manager's eight at +0x1950, 0xB8 bytes
// each) by assigning it a default-constructed slot (0x140142510). A new slot has its flags cleared, its keys and
// handles -1, its counters and pointers zero, and its two 0x14-byte entries reset (constructed, then reset again by
// the slot's constructor).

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
    bool bActive = false;                            // +0x04
};

struct ControllerSlotEntry
{
    int nKey = -1;                                   // +0x00
    int nHandle = -1;                                // +0x04
    short nValue = 0;                                // +0x08
    int nCount = 0;                                  // +0x0C
    int nTime = 0;                                   // +0x10

    void Reset()
    {
        nKey = -1;
        nHandle = -1;
        nValue = 0;
        nCount = 0;
        nTime = 0;
    }
};

struct D2ControllerSlotStrc
{
    bool bFlag0x00 = false;                          // +0x00
    bool bFlag0x01 = false;                          // +0x01
    bool bFlag0x02 = false;                          // +0x02
    int nValues0x04[4] = {};                         // +0x04
    bool bFlag0x14 = false;                          // +0x14
    int nKey0x18 = -1;                               // +0x18
    int nKey0x1C = -1;                               // +0x1C
    bool bFlag0x20 = false;                          // +0x20
    int nKey0x24 = -1;                               // +0x24
    int nKey0x28 = -1;                               // +0x28
    ControllerHighlight tFirst;                      // +0x2C
    ControllerHighlight tSecond;                     // +0x34
    int nFirstKey = -1;                              // +0x3C
    int nSecondKey = -1;                             // +0x40
    bool bFlag0x44 = false;                          // +0x44
    long long nValue0x48 = 0;                        // +0x48
    long long nValue0x50 = 0;                        // +0x50
    long long nValue0x58 = 0;                        // +0x58
    long long nValue0x60 = 0;                        // +0x60
    int nValue0x68 = 0;                              // +0x68
    short nValue0x6C = 0;                            // +0x6C
    long long nValue0x70 = 0;                        // +0x70
    bool bFlag0x78 = false;                          // +0x78
    long long nValue0x80 = 0;                        // +0x80
    int nValue0x88 = 0;                              // +0x88
    ControllerSlotEntry aEntries[2];                 // +0x8C

    D2ControllerSlotStrc()
    {
        for (ControllerSlotEntry& tEntry : aEntries)
        {
            tEntry.Reset();
        }
    }

    D2ControllerSlotStrc& operator=(D2ControllerSlotStrc&& tOther);   // 0x0000000140142510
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

// 0x0000000140149FA0
void sub_0000000140149FA0(D2ControllerManagerStrc* pManager, unsigned int nSlot)
{
    pManager->tSlots[nSlot] = D2ControllerSlotStrc();
}
