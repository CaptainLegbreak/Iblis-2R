// Based on Iblis-Codex's ACT2Q6_DeleteAllHoradricItemsAndOpenTomb (1.14d 0x0059DD80, Source/D2Game/Quests/a2q6.cpp)
// and D2MOO (MIT): the Horadric Staff is placed in the orifice: the staff items are removed from the player and the
// party, the tomb opens after a timer, the orifice starts its animation. D2R also removes the Tome ('tr1 '), and the
// timer length comes from the Horadric staff missile's range formula.
#include "D2Assert.h"

struct D2BitBufferStrc;
struct D2DynamicPathStrc;
struct D2ActiveRoomStrc;

struct D2GameStrc
{
    char _unk0x000[0x104];
    unsigned char nDifficulty;                       // +0x104
    char _unk0x105[0x1];
    unsigned char nDataSet;                          // +0x106
};

struct D2StaticPathStrc
{
    char _unk0x00[0x10];
    int nX;                                          // +0x10
    int nY;                                          // +0x14
};

struct D2UnitStrc
{
    unsigned int dwUnitType;                         // +0x00
    char _unk0x04[0x34];
    union
    {
        D2DynamicPathStrc* pDynamicPath;             // +0x38
        D2StaticPathStrc* pStaticPath;               // +0x38
    };
};

struct D2PlayerDataStrc
{
    unsigned char unk0x00[0x40];
    D2BitBufferStrc* pQuestData[3];                  // +0x40
};

struct D2Act2Quest6Strc
{
    char _unk0x00[0x3];
    unsigned char bTimerActive;                      // +0x03
    char _unk0x04[0x9];
    unsigned char bObjectsNeedUpdate;                // +0x0D
    unsigned char bStaffItemsRemoved;                // +0x0E
};

struct D2QuestDataStrc
{
    int nQuestId;                                    // +0x00
    int _unk0x04;
    D2GameStrc* pGame;                               // +0x08
    char _unk0x10[0x10];
    D2Act2Quest6Strc tQuestDataEx;                   // +0x20
};

struct D2MissilesTxt
{
    char _unk0x000[0xBC];
    unsigned int nRangeCalc;                        // +0xBC
    char _unk0x0C0[0x1CC - 0xC0];
};

struct D2OptionalBoolStrc
{
    D2OptionalBoolStrc() : bHasValue(false) {}

    bool bValue;                                     // +0x00
    bool bHasValue;                                  // +0x01
};

struct D2DetailedAssertSite
{
    const char* szFile;
    int nLine;
    const char* szExpression;
    const char* szTitle;
    const char* szDetails;
};

using Size = unsigned long long;
bool D2_ReportDetailedAssert(D2DetailedAssertSite* pSite);   // 0x0000000140075FF0
bool D2_ReportSizeComparison(D2DetailedAssertSite* pSite, const Size* pValue, const Size* pSize);   // 0x0000000140075BF0

struct D2MissilesVector
{
    D2MissilesTxt* pData;
    Size nSize;

    __forceinline const D2MissilesTxt& operator[](Size n) const
    {
        if (n >= nSize)
        {
            if ([&n, this](...) -> bool
            {
#line 459 "package_cache\\blz\\3.11.4\\include\\blz\\vector.h"
                static D2DetailedAssertSite site = { __FILE__, __LINE__, "n", "Assertion Failed", "BC_ASSERT: n < m_size" };
                return D2_ReportSizeComparison(&site, &n, &nSize);
            }())
                __debugbreak();
        }
        return pData[n];
    }

    Size size() const { return nSize; }
};

struct D2DataTables
{
    unsigned char pad0x00[0x1120];
    D2MissilesVector missileStats;                   // +0x1120
};

typedef int(*QUESTTIMER)(D2GameStrc* pGame, D2QuestDataStrc* pQuestData);
typedef void(*PartyCallbackFunction)(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pArgs);

D2DataTables* DATATBLS_GetDataTables(unsigned char nDataSet); // 0x0000000140300A90
void DUNGEON_ToggleHasPortalFlag(D2ActiveRoomStrc* pRoom, int bReset);   // 0x00000001402F0530
void QUESTRECORD_SetQuestState(D2BitBufferStrc* hQuestRecord, int nQuest, int nState);   // 0x0000000140325C00
int PATH_GetXPosition(D2DynamicPathStrc* pPath);   // 0x0000000140341A20
int PATH_GetYPosition(D2DynamicPathStrc* pPath);   // 0x0000000140341A30
D2PlayerDataStrc* UNITS_GetPlayerData(D2UnitStrc* pUnit);   // 0x000000014034B240
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x000000014034B440
void UNITS_ChangeAnimMode(D2UnitStrc* pUnit, int nMode);   // 0x000000014034E5F0
D2ActiveRoomStrc* COLLISION_GetRoomBySubTileCoordinates(D2ActiveRoomStrc* pRoom, int nX, int nY);   // 0x000000014038DFB0
int MISSILE_EvaluateMissileFormula(unsigned char nDataSet, D2UnitStrc* pMissile, D2UnitStrc* pOwner, unsigned int nCalc, int nMissileId, int nSkillLevel);   // 0x00000001403B4A90
unsigned short SUNIT_GetPartyId(D2UnitStrc* pPlayer);   // 0x000000014048E480
void PARTY_IteratePartyMembers(D2GameStrc* pGame, unsigned short nPartyId, PartyCallbackFunction pCallback, void* pArgs);   // 0x0000000140506ED0
void QUESTS_TriggerFX(D2GameStrc* pGame, unsigned char nFX);   // 0x0000000140517DB0
D2QuestDataStrc* QUESTS_GetQuestData(D2GameStrc* pGame, int nId);   // 0x0000000140518220
void QUESTS_CreateTimer(D2QuestDataStrc* pQuestData, QUESTTIMER pfTimer, int nTicks);   // 0x0000000140518680
void sub_0000000140518720(D2GameStrc* pGame, D2UnitStrc* pUnit, unsigned int nTag, const D2OptionalBoolStrc& tFlag);   // 0x0000000140518720
void sub_00000001405A1DD0(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pArgs);   // 0x00000001405A1DD0
bool ACT2Q6_Timer_UpdateObjects(D2GameStrc* pGame, D2QuestDataStrc* pQuestData);   // 0x00000001405A1FD0

inline const D2MissilesTxt* DATATBLS_GetMissilesTxtRecordChecked(unsigned char nDataSet, int nClass)
{
    const D2DataTables* dataTable = DATATBLS_GetDataTables(nDataSet);
    if (!(nClass >= 0 && size_t(nClass) < dataTable->missileStats.size()))
    {
        if ([](...) -> bool
        {
#line 990 "D2Common\\include\\D2Common\\CmnAccess.h"
            static D2DetailedAssertSite site = { __FILE__, __LINE__, "", "Assertion Failed", "BC_ASSERT: nClass >= 0 && size_t(nClass) < dataTable->missileStats.size()" };
            return D2_ReportDetailedAssert(&site);
        }())
            __debugbreak();
    }

    if (nClass < 0 || size_t(nClass) >= dataTable->missileStats.size())
        return nullptr;

    return &dataTable->missileStats[size_t(nClass)];
}

inline int UNITS_GetClientX(const D2UnitStrc* pUnit)
{
#line 1706 "D2Common\\include\\D2Common\\CmnAccess.h"
    D2_ASSERT(pUnit);
    switch (static_cast<int>(pUnit->dwUnitType))
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pStaticPath->nX;
    default:
        return pUnit->pDynamicPath ? PATH_GetXPosition(pUnit->pDynamicPath) : 0;
    }
}

inline int UNITS_GetClientY(const D2UnitStrc* pUnit)
{
#line 1738 "D2Common\\include\\D2Common\\CmnAccess.h"
    D2_ASSERT(pUnit);
    switch (static_cast<int>(pUnit->dwUnitType))
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pStaticPath->nY;
    default:
        return pUnit->pDynamicPath ? PATH_GetYPosition(pUnit->pDynamicPath) : 0;
    }
}

// 0x00000001405A0090
void ACT2Q6_DeleteAllHoradricItemsAndOpenTomb(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pObject)
{
    sub_0000000140518720(pGame, pUnit, ' 1rt', D2OptionalBoolStrc());
    sub_0000000140518720(pGame, pUnit, ' tsh', D2OptionalBoolStrc());
    sub_0000000140518720(pGame, pUnit, ' piv', D2OptionalBoolStrc());
    sub_0000000140518720(pGame, pUnit, ' fsm', D2OptionalBoolStrc());

    D2BitBufferStrc* pQuestFlags = UNITS_GetPlayerData(pUnit)->pQuestData[pGame->nDifficulty];
    QUESTRECORD_SetQuestState(pQuestFlags, 10, 0);
    pQuestFlags = UNITS_GetPlayerData(pUnit)->pQuestData[pGame->nDifficulty];
    QUESTRECORD_SetQuestState(pQuestFlags, 10, 13);

    const unsigned short nPartyId = SUNIT_GetPartyId(pUnit);
    if (nPartyId != 0xFFFF)
    {
        PARTY_IteratePartyMembers(pGame, nPartyId, sub_00000001405A1DD0, nullptr);
    }

    QUESTS_TriggerFX(pGame, 3);

    const D2MissilesTxt* pMissilesTxtRecord = DATATBLS_GetMissilesTxtRecordChecked(pGame->nDataSet, 338);
    const int nTicks = (MISSILE_EvaluateMissileFormula(pGame->nDataSet, nullptr, nullptr, pMissilesTxtRecord->nRangeCalc, 338, 1) - 75) / 20;

    D2QuestDataStrc* pQuestData = QUESTS_GetQuestData(pGame, 13);
    D2Act2Quest6Strc* pQuestDataEx = &pQuestData->tQuestDataEx;
    pQuestDataEx->bObjectsNeedUpdate = 1;
    pQuestDataEx->bStaffItemsRemoved = 1;
    if (!pQuestDataEx->bTimerActive)
    {
        // the timer returns bool in the verified tree; QUESTS_CreateTimer takes the int-returning QUESTTIMER
        QUESTS_CreateTimer(pQuestData, (QUESTTIMER)ACT2Q6_Timer_UpdateObjects, nTicks);
        pQuestDataEx->bTimerActive = 1;
    }

    UNITS_ChangeAnimMode(pObject, 1);

    D2ActiveRoomStrc* hRoomObject = UNITS_GetRoom(pObject);
#line 1516 "D2Game\\src\\Quests\\a2q6.cpp"
    D2_ASSERT(hRoomObject);

    const int nY = UNITS_GetClientY(pObject) + 3;
    D2ActiveRoomStrc* pRoom = COLLISION_GetRoomBySubTileCoordinates(hRoomObject, UNITS_GetClientX(pObject) - 13, nY);
    DUNGEON_ToggleHasPortalFlag(hRoomObject, 0);
    if (pRoom)
    {
        DUNGEON_ToggleHasPortalFlag(pRoom, 0);
    }
}
