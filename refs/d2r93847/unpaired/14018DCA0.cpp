// 0x000000014018DCA0  Source/D2Client/Game/TargetingController.cpp
// D2R-only (controller targeting): the unit a target slot remembers: finds the unit by the id and type stored in
// the slot's entry (twelve 12-byte entries at +0xC20, array.h line 155 bounds assert).

using Size = unsigned long long;

struct D2UnitStrc;

struct D2DetailedAssertSite
{
    const char* szFile;
    int nLine;
    const char* szExpression;
    const char* szTitle;
    const char* szDetails;
};

bool D2_ReportSizeComparison(D2DetailedAssertSite* pSite, const Size* pValue, const Size* pSize);   // 0x0000000140075BF0
D2UnitStrc* sub_000000014009A5D0_FindUnit(int nUnitId, int nUnitType);   // 0x000000014009A5D0

struct TargetSlot
{
    int nUnitId;                                     // +0x00
    int nUnitType;                                   // +0x04
    int nUnk08;                                      // +0x08
};

struct TargetSlotArray
{
    TargetSlot aSlots[12];

    __forceinline TargetSlot& operator[](Size n)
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
        return aSlots[n];
    }
};

struct TargetingController
{
    char _unk0x000[0xC20];
    TargetSlotArray tSlots;                          // +0xC20
};

// 0x000000014018DCA0
D2UnitStrc* sub_000000014018DCA0(TargetingController* pController, int nSlot)
{
    const int nUnitType = pController->tSlots[nSlot].nUnitType;
    TargetSlotArray& tSlots = pController->tSlots;
    int const tArg1 = tSlots[nSlot].nUnitId;
    return sub_000000014009A5D0_FindUnit(tArg1, nUnitType);
}
