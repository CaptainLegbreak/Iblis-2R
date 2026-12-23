#include "D2Assert.h"

struct D2UnitStrc;
struct UnitEvent;
struct D2SeedStrc
{
    unsigned int nLowSeed;                  // 0x00
    unsigned int nHighSeed;                 // 0x04
};
struct D2GameStrc
{
    char unk0x00[0x106];
    unsigned char nItemsTxtVersion;         // 0x106
    char unk0x107[0x69];
    int dwGameFrame;                        // 0x170
};
struct D2DynamicPathStrc
{
    unsigned short wOffsetX;                // 0x00
    unsigned short wPosX;                   // 0x02
    unsigned short wOffsetY;                // 0x04
    unsigned short wPosY;                   // 0x06
    char unk0x08[0x68];
    D2UnitStrc* pTargetUnit;                // 0x70
};
struct D2StaticPathStrc
{
    char unk0x00[0x10];
    int nXPos;                              // 0x10
    int nYPos;                              // 0x14
};
struct D2StatListStrc
{
    char unk0x00[0x1C];
    int dwFlags;                            // 0x1C
};
struct AiCommand
{
    int unk0x00;
    int unk0x04;
    int unk0x08;
    int unk0x0C;
    int nCommand;                           // 0x10
    int nTargetType;                        // 0x14
    int y;                                  // 0x18
    int nKind;                              // 0x1C
    void* unk0x20;                          // 0x20
};
struct D2AiControlStrc
{
    char unk0x00[0x3C];
    int n3C;                                // 0x3C
    int n40;                                // 0x40
    int dwAiParam[3];                       // 0x44
    AiCommand* pCurrentCommand;             // 0x50
    char unk0x58[0x8];
    D2GameStrc* pGame;                      // 0x60
    int dwOwnerGUIDEx;                      // 0x68
    int dwOwnerTypeEx;                      // 0x6C
};
struct D2PathInfoStrc
{
    char unk0x00[0x20];
    int nField20;                           // 0x20
};
struct D2MonsterDataStrc
{
    void* pMonStatsTxt;                     // 0x00
    char unk0x08[0x30];
    D2AiControlStrc* pAiControl;            // 0x38
    D2PathInfoStrc* pPathInfo;              // 0x40
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    int dwUnitId;                           // 0x008
    int dwAnimMode;                         // 0x00C
    D2MonsterDataStrc* pMonsterData;        // 0x010
    char unk0x18[0x10];
    D2SeedStrc pSeed;                       // 0x028
    char unk0x30[0x8];
    union
    {
        D2DynamicPathStrc* pDynamicPath;    // 0x038
        D2StaticPathStrc* pStaticPath;      // 0x038
    };
    char unk0x40[0x48];
    D2StatListStrc* stats;                  // 0x088
    char unk0x90[0x94];
    unsigned int dwFlagEx;                  // 0x124
    unsigned int secondaryFlags;            // 0x128
    int dwOwnerGUID;                        // 0x12C
    char unk0x130[0x18];
    UnitEvent* pLinkedUnits;                // 0x148
    char unk0x150[0x6D];
    unsigned char nItemsTxtVersion;         // 0x1BD
};
struct D2DataTablesStrc
{
    char unk0x000[0x2D0];
    int nStatesTxtRecordCount;              // 0x2D0
    char unk0x2D4[0xFC4];
    int nItemStatCostTxtRecordCount;        // 0x1298
};
struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};
extern D2DataTablesSlotStrc g_aDataTables[];   // 0x0000000141E14C40

__forceinline D2DataTablesStrc* DATATBLS_GetDataTables(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pDataTables;
}

inline D2AiControlStrc* AIGENERAL_GetAiControlFromUnit(D2UnitStrc* pUnit)
{
    if (!pUnit->pMonsterData)
        return nullptr;
    return pUnit->pMonsterData->pAiControl;
}

__forceinline int UNITS_GetXPosition(D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pStaticPath->nXPos;
    default:
        if (pUnit->pDynamicPath)
            return pUnit->pDynamicPath->wPosX;
        return 0;
    }
}

__forceinline int UNITS_GetYPosition(D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pStaticPath->nYPos;
    default:
        if (pUnit->pDynamicPath)
            return pUnit->pDynamicPath->wPosY;
        return 0;
    }
}

void sub_0000000140378760(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x0000000140378760

inline D2UnitStrc* SUNIT_GetTargetUnit(D2GameStrc* pGame, D2UnitStrc* pUnit)
{
    sub_0000000140378760(pGame, pUnit);
    D2_ASSERT(pUnit);
    D2_ASSERT(pUnit->dwUnitType != 5);
    D2DynamicPathStrc* pPath = pUnit->pDynamicPath;
    D2UnitStrc* pTarget = pPath ? pPath->pTargetUnit : nullptr;
    return pTarget != pUnit ? pTarget : nullptr;
}

struct UnitEvent
{
    unsigned char type;                     // 0x00
    char unk0x01[0x37];
    UnitEvent* next;                        // 0x38
};
void sub_0000000140335020(D2GameStrc* pGame, UnitEvent* pEvent);   // 0x0000000140335020

inline void D2GAME_EVENTS_Delete(D2GameStrc* pGame, D2UnitStrc* pUnit, int nEventType)
{
    if (!pUnit)
        return;
    UnitEvent* pEvent = pUnit->pLinkedUnits;
    while (pEvent)
    {
        UnitEvent* pNext = pEvent->next;
        if (pEvent->type == nEventType)
            sub_0000000140335020(pGame, pEvent);
        pEvent = pNext;
    }
}

struct D2SkillsTxt
{
    char unk0x00[0x74];
    short wAuraStat[6];                     // 0x74
    int dwAuraLenCalc;                      // 0x80
    char unk0x84[0x4];
    int dwAuraStatCalc[6];                  // 0x88
    char unk0xA0[0x2];
    short wAuraTargetState;                 // 0xA2
};
struct D2CurseArgStrc
{
    D2GameStrc* pGame;                      // 0x00
    D2UnitStrc* pUnit;                      // 0x08
    int bResetAi;                           // 0x10
    int bUpdateAnimRate;                    // 0x14
    int nSkillId;                           // 0x18
    int nSkillLevel;                        // 0x1C
    int nOwnerGUID;                         // 0x20
    int nDuration;                          // 0x24
    int nAuraStat[6];                       // 0x28
    int nAuraStatCalc[6];                   // 0x40
    int nAuraTargetState;                   // 0x58
    char unk0x5C[0x4];
    short nAuraEvent[4];                    // 0x60
    short nAuraEventFunc[4];                // 0x68
};
typedef int (*FindTargetFilter)(D2GameStrc* pGame, D2UnitStrc* pUnit);
struct FindTargetSearch
{
    D2UnitStrc* pBest;                      // 0x00
    int nBestDistance;                      // 0x08
    int nX;                                 // 0x0C
    int nY;                                 // 0x10
    FindTargetFilter pfFilter;              // 0x18
};
struct D2ActiveRoomStrc;
struct D2AuraPositionStrc
{
    D2ActiveRoomStrc* pRoom;                // 0x00
    int nX;                                 // 0x08
    int nY;                                 // 0x0C
};
struct D2AuraCallbackStrc;
struct Context;
struct StatRecord
{
    char unk0x00[0x5];
    unsigned char nFlags5;                  // 0x05
};
typedef int (*AuraCallback)(D2AuraCallbackStrc* pAuraCallback, D2UnitStrc* pUnit);
struct Object_1402019A0;
const D2SkillsTxt* sub_000000014006CD90(unsigned char nVersion, int nSkill);   // 0x000000014006CD90
StatRecord* sub_00000001400F94C0(unsigned char nVersion, int nId);   // 0x00000001400F94C0
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x000000014027EBF0
void sub_000000014027EC60(D2UnitStrc* pUnit, D2UnitStrc* pTarget);   // 0x000000014027EC60
int sub_00000001402C1610(unsigned char nVersion, Object_1402019A0* pUnit, int nCalc, int nSkillId, int nLevel);   // 0x00000001402C1610
void Event(D2GameStrc* pGame, D2UnitStrc* pUnit, int nType, unsigned int nFrame, void* pCallback, int nArg6, int nArg7, int nArg8);   // 0x0000000140336310
int sub_0000000140379B10(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pTarget, bool bCheckHostile);   // 0x0000000140379B10
void SKILLS_IterateAuraTargets(D2GameStrc* pGame, D2UnitStrc* pUnit, D2AuraPositionStrc tPosition, int nRange, unsigned int dwFilter, AuraCallback pfCallback, void* pArgs, int nFlags, const char* pUnused9, int nUnused10);   // 0x00000001403ACFE0
int sub_00000001403ADCF0(Context* pContext, D2UnitStrc* pUnit);   // 0x00000001403ADCF0
int sub_000000014045AB40(D2UnitStrc* pUnit, void* pArg);   // 0x000000014045AB40
int sub_000000014046FA30(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x000000014046FA30

inline D2UnitStrc* SKILLS_FindNearestTarget(D2GameStrc* pGame, D2UnitStrc* pUnit, int nRange, unsigned int dwFilter, FindTargetFilter pfFilter)
{
    FindTargetSearch tSearch;
    tSearch.pBest = nullptr;
    tSearch.nBestDistance = 0x7FFFFFFF;
    tSearch.nX = UNITS_GetXPosition(pUnit);
    tSearch.nY = UNITS_GetYPosition(pUnit);
    tSearch.pfFilter = pfFilter;
    D2AuraPositionStrc tPosition;
    tPosition.pRoom = UNITS_GetRoom(pUnit);
    tPosition.nX = 0;
    tPosition.nY = 0;
    // the callee never reads its last two arguments and the image stores neither: what was passed isn't known
    SKILLS_IterateAuraTargets(pGame, pUnit, tPosition, nRange, dwFilter, reinterpret_cast<AuraCallback>(sub_00000001403ADCF0), &tSearch, 0, nullptr, 0);
    return tSearch.pBest;
}

// Curses the target, or the nearest monster that takes it, with the skill's state and stats, makes its AI think again at once and stores the caster in it.
// 0x000000014046FAE0
int sub_000000014046FAE0(D2GameStrc* pGame, D2UnitStrc* pUnit, int nSkillId, int nSkillLevel)
{
    const D2SkillsTxt* pSkillsTxt = sub_000000014006CD90(pGame->nItemsTxtVersion, nSkillId);
    if (!pSkillsTxt || pSkillsTxt->wAuraTargetState < 0 || pSkillsTxt->wAuraTargetState >= DATATBLS_GetDataTables(pGame->nItemsTxtVersion)->nStatesTxtRecordCount)
        return 0;
    D2UnitStrc* pTarget = SUNIT_GetTargetUnit(pGame, pUnit);
    if (!pTarget || !sub_000000014046FA30(pGame, pTarget) || !sub_0000000140379B10(pGame, pUnit, pTarget, true))
    {
        pTarget = SKILLS_FindNearestTarget(pGame, pUnit, 20, 0x8783, sub_000000014046FA30);
        if (!pTarget)
            return 0;
    }
    D2CurseArgStrc tCurse = {};
    tCurse.nDuration = sub_00000001402C1610(pGame->nItemsTxtVersion, reinterpret_cast<Object_1402019A0*>(pUnit), pSkillsTxt->dwAuraLenCalc, nSkillId, nSkillLevel);
    tCurse.pGame = pGame;
    tCurse.pUnit = pUnit;
    tCurse.bResetAi = 1;
    tCurse.nSkillId = nSkillId;
    tCurse.nSkillLevel = nSkillLevel;
    tCurse.nOwnerGUID = pUnit->dwOwnerGUID;
    for (int i = 0; i < 6; ++i)
    {
        if (pSkillsTxt->wAuraStat[i] < 0 || pSkillsTxt->wAuraStat[i] >= DATATBLS_GetDataTables(pGame->nItemsTxtVersion)->nItemStatCostTxtRecordCount)
        {
            tCurse.nAuraStat[i] = -1;
            break;
        }
        StatRecord* pRecord = sub_00000001400F94C0(pGame->nItemsTxtVersion, pSkillsTxt->wAuraStat[i]);
        if (!pRecord)
            break;
        if (pRecord->nFlags5 & 1)
            tCurse.bUpdateAnimRate = 1;
        tCurse.nAuraStat[i] = pSkillsTxt->wAuraStat[i];
        tCurse.nAuraStatCalc[i] = sub_00000001402C1610(pGame->nItemsTxtVersion, reinterpret_cast<Object_1402019A0*>(pUnit), pSkillsTxt->dwAuraStatCalc[i], nSkillId, nSkillLevel);
    }
    tCurse.nAuraTargetState = pSkillsTxt->wAuraTargetState;
    sub_000000014045AB40(pTarget, &tCurse);
    if (pTarget->dwUnitType == 1)
    {
        D2AiControlStrc* pAiControl = AIGENERAL_GetAiControlFromUnit(pTarget);
        pAiControl->n3C = -1;
        pAiControl->n40 = 1;
    }
    D2GAME_EVENTS_Delete(pGame, pTarget, 2);
    Event(pGame, pTarget, 2, pGame->dwGameFrame + 1, nullptr, 0, 0, 0);
    sub_000000014027EC60(pTarget, pUnit);
    return 1;
}
