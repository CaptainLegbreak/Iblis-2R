// 0x00000001413B01A0  D2BackendServices\src\ClientTerrorZoneService.cpp
// D2R-only (Terror Zones, client service). Whether a zone group is done: a group marked done (+0x00) is; otherwise
// every child group (0x20 bytes each) must be done, and the share of done children must reach the level group's
// percentage (+0x08 of its record, out of 100; a non-positive percentage is never reached).
#include "D2Assert.h"

bool D2_ReportAssertMessageArgs(D2AssertSite* pSite, const char* szFormat, ...);   // 0x000000014013F820

// a message assert whose lambda captures by reference and passes the values on to the reporter
#define D2_ASSERT_MSGV(expr, msg, ...) \
    do { if (!(expr)) { if ([&](...) -> bool { \
        static D2AssertSite site = { __FILE__, __LINE__, #msg, "Assertion Failed" }; \
        return D2_ReportAssertMessageArgs(&site, msg, __VA_ARGS__); }()) __debugbreak(); } } while (0)

struct TerrorZoneLevelGroupTxt
{
    unsigned char pad0000[0x08];
    int nPercent;                                      // +0x08
    unsigned char pad000C[0x14 - 0x0C];
    unsigned int nGroupTotal;                          // +0x14
};

struct TerrorZoneGroupState
{
    bool bDone;                                        // +0x00
    unsigned char pad0001[0x03];
    int nLevelGroup;                                   // +0x04
    TerrorZoneGroupState* pChildren;                   // +0x08
    unsigned long long nChildren;                      // +0x10
    unsigned char pad0018[0x20 - 0x18];
};

const TerrorZoneLevelGroupTxt* sub_000000014032C5A0_GetLevelGroupRecord(unsigned char nDataSet, int nLevelGroup);   // 0x000000014032C5A0

// 0x00000001413B01A0
bool sub_00000001413B01A0_IsGroupDone(const TerrorZoneGroupState* pGroup, unsigned char nDataSet)
{
    if (pGroup->bDone)
    {
        return true;
    }

    unsigned int nDone = 0;
    const TerrorZoneGroupState* pEnd = pGroup->pChildren + pGroup->nChildren;
    for (const TerrorZoneGroupState* pChild = pGroup->pChildren; pChild != pEnd; ++pChild)
    {
        if (!sub_00000001413B01A0_IsGroupDone(pChild, nDataSet))
        {
            return false;
        }
        ++nDone;
    }

    const TerrorZoneLevelGroupTxt* pRecord = sub_000000014032C5A0_GetLevelGroupRecord(nDataSet, pGroup->nLevelGroup);
#line 548 "D2BackendServices\\src\\ClientTerrorZoneService.cpp"
    D2_ASSERT(pRecord);
#line 550 "D2BackendServices\\src\\ClientTerrorZoneService.cpp"
    D2_ASSERT_MSGV(pRecord->nGroupTotal > 0, "Somehow have a level group with no groupTotal.", pRecord);

    const float fRequired = pRecord->nPercent / 100.0f;
    if (fRequired <= 0.0f)
    {
        return false;
    }

    if (fRequired > static_cast<float>(nDone) / static_cast<float>(pRecord->nGroupTotal))
    {
        return false;
    }

    return true;
}
