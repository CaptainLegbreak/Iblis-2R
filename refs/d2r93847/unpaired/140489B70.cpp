// 0x0000000140489B70  D2Game\src\Game\Level.cpp
// D2R-only (Terror Zones; "desecrated" in the code): whether a level is terrorized in this game. The level's monster
// region (0x140508740) and the game's terror-zone array (+0x5820, 0x90-byte entries keyed by level id) must agree
// (line 641 asserts "Desecration mismatch between monster region and array"); a level without a region is not.
#include "D2Assert.h"

bool D2_ReportAssertMessage(D2AssertSite* pSite, const char* szFormat, ...);   // 0x0000000140078E50

// the message assert of the verified 0x14033D1A0
#define D2_ASSERT_MSG(expr, msg) \
    do { if (!(expr)) { if ([](...) -> bool { \
        static D2AssertSite site = { __FILE__, __LINE__, #msg, "Assertion Failed" }; \
        return D2_ReportAssertMessage(&site, msg); }()) __debugbreak(); } } while (0)

struct D2MonsterRegionListStrc;
struct D2MonsterRegionStrc;

struct D2TerrorZoneEntryStrc
{
    int nLevelId;                                      // +0x00
    char _unk0x04[0x90 - 0x04];
};

struct D2GameStrc
{
    char _unk0x0000[0x1D0];
    D2MonsterRegionListStrc* pMonsterRegions;          // +0x1D0
    char _unk0x01D8[0x5820 - 0x1D8];
    D2TerrorZoneEntryStrc* pTerrorZones;               // +0x5820
    unsigned long long nTerrorZones;                   // +0x5828
};

D2MonsterRegionStrc* sub_0000000140508740(D2MonsterRegionListStrc* pList, int nLevelId);   // 0x0000000140508740
bool sub_0000000140509580(D2MonsterRegionStrc* pRegion);   // 0x0000000140509580

static __forceinline bool HasTerrorZone(D2GameStrc* pGame, int nLevelId)
{
    D2TerrorZoneEntryStrc* const pEnd = pGame->pTerrorZones + pGame->nTerrorZones;
    for (D2TerrorZoneEntryStrc* pEntry = pGame->pTerrorZones; pEntry != pEnd; ++pEntry)
    {
        if (pEntry->nLevelId == nLevelId)
            return true;
    }
    return false;
}

// 0x0000000140489B70
bool sub_0000000140489B70(D2GameStrc* pGame, int nLevelId)
{
    D2MonsterRegionStrc* pRegion = sub_0000000140508740(pGame->pMonsterRegions, nLevelId);
    if (!pRegion)
        return false;

    const bool bInArray = HasTerrorZone(pGame, nLevelId);
    if (bInArray != sub_0000000140509580(pRegion))
    {
#line 641 "D2Game\\src\\Game\\Level.cpp"
        D2_ASSERT_MSG(false, "Desecration mismatch between monster region and array");
        return false;
    }
    return bInArray;
}
