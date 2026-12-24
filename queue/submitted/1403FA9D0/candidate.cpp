// SKILLS_SrvDo029_ThunderStorm (1.14d 0x005CA4D0, body from Iblis-Codex): while the storm's state is on, a bolt goes to the next target around the
// caster, and otherwise the state is put on the caster.
#include "D2Assert.h"

struct D2UnitStrc;
struct D2GameStrc
{
    char p000[0x106];
    unsigned char nItemsTxtVersion;         // 0x106
};
struct D2DynamicPathStrc
{
    unsigned short nOffsetX;                // 0x00
    unsigned short nX;                      // 0x02
    unsigned short nOffsetY;                // 0x04
    unsigned short nY;                      // 0x06
};
struct D2StaticPathStrc
{
    char p00[0x10];
    int nX;                                 // 0x10
    int nPosY;                              // 0x14
};
struct D2LevelStrc_2
{
    char p000[0x1F8];
    int nLevelId;                           // 0x1F8
};
struct RoomData_1403FA9D0
{
    char p00[0x90];
    D2LevelStrc_2* pLevel;                  // 0x90
};
struct D2ActiveRoomStrc
{
    char p00[0x18];
    RoomData_1403FA9D0* data;               // 0x18
};
struct D2SkillsTxt
{
    short nSkillId;                         // 0x000
    char p002[0x66];
    short wSrvMissileA;                     // 0x068
    char p06A[0x16];
    int dwAuraLenCalc;                      // 0x080
    char p084[0x1C];
    short wAuraState;                           // 0x0A0
    char p0A2[0x12E];
    int nParam7;                            // 0x1D0
};
struct D2SkillStrc
{
    D2SkillsTxt* pSkillsTxt;                // 0x00
    D2SkillStrc* pNextSkill;                // 0x08
    char p10[0x18];
    unsigned char nParam2;                  // 0x28
    char p29[0x7];
    int nTargetGUID;                        // 0x30
    char p34[0xC];
    int nSkillLevel;                        // 0x40
    char p3C[0x8];
    int nOwnerGUID;                         // 0x4C
    char p48[0x4];
    int bExcludeFromHighest;                // 0x54
};
struct D2SkillListStrc
{
    D2SkillStrc* pFirstSkill;               // 0x00
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    int id;                                 // 0x008
    char p00C[0x2C];
    union { D2DynamicPathStrc* pDynamicPath; D2StaticPathStrc* pStaticPath; }; // 0x038
    char p040[0xC0];
    D2SkillListStrc* pSkills;               // 0x100
    char p108[0x24];
    int dwOwnerGUID;                        // 0x12C
};
struct D2DataTablesStrc
{
    char p0000[0x298];
    int nStates;                            // 0x0298
    char p02D4[0xE8C];
    int nMissileCount;                      // 0x1128
};
struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pTables;              // 0x00
    void* pUnused;                          // 0x08
};
extern D2DataTablesSlotStrc g_aDataTables[];   // 0x0000000141D259C0
struct StatRecord;
struct StatList;
struct D2CurseStrc
{
    D2UnitStrc* pUnit;                      // 0x00
    D2UnitStrc* pTarget;                    // 0x08
    int nSkill;                             // 0x10
    int nSkillLevel;                        // 0x14
    int nDuration;                          // 0x18
    int nStat;                              // 0x1C
    int nStatValue;                         // 0x20
    int nState;                             // 0x24
    void (*pStateRemoveCallback)(D2GameStrc* pGame, D2UnitStrc* pUnit, int nState);   // 0x28
};

D2SkillsTxt* sub_0000000140067390(unsigned char nVersion, int nSkill);   // 0x0000000140067390
// iblis: differs the same record under the type name this unit uses
unsigned int sub_0000000140255660(D2UnitStrc* pUnit, int nState);   // 0x0000000140255660
StatList* sub_000000014020EC20(D2UnitStrc* pUnit, int nState);   // 0x000000014020EC20
// iblis: differs the same objects under the type names this unit uses
StatRecord* sub_00000001400DD5D0(unsigned char nVersion, int nStat);   // 0x00000001400DD5D0
int sub_000000014020BB00(StatList* pStatList, int nKey, StatRecord* pRecord);   // 0x000000014020BB00
D2UnitStrc* sub_00000001403625B0(D2GameStrc* pGame, D2UnitStrc* pUnit, int nX, int nY, int nRange, int nFlags, int nUnitId, void* pCallback);   // 0x00000001403625B0
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x0000000140237CA0
D2UnitStrc* sub_0000000140363CE0(D2GameStrc* pGame, D2UnitStrc* pUnit, int nSkill, int nLevel, int nOwnerGUID, int nMissile, int nX, int nY);   // 0x0000000140363CE0
// iblis: differs the same objects under the type names this unit uses
void MISSMODE_SrvDmgHitHandler(D2GameStrc* pGame, D2UnitStrc* pMissile, D2UnitStrc* pTarget, int nArg4);   // 0x00000001403AC520
void Remove(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x000000014032A3A0
void sub_000000014036F000(D2UnitStrc* pUnit, D2UnitStrc* pTarget, unsigned short nSkill, unsigned short nLevel, int nArg5, int nArg6, unsigned char nArg7);   // 0x000000014036F000
int sub_000000014028D240(unsigned char nVersion, D2UnitStrc* pUnit, int nCalc, int nSkill, int nLevel);   // 0x000000014028D240
StatList* ApplyState(D2CurseStrc* pCurse);   // 0x0000000140363230
// iblis: differs the same object under the type this unit uses
int STATLIST_SetStatValue(unsigned char nVersion, StatList* pStatList, int nStat, int nValue, unsigned short nLayer);   // 0x000000014020E3E0

__forceinline D2DataTablesStrc* GetTables(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pTables;
}

__forceinline int GetX(D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pStaticPath->nX;
    default:
        if (pUnit->pDynamicPath)
            return pUnit->pDynamicPath->nX;
        return 0;
    }
}

__forceinline int GetY(D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pStaticPath->nPosY;
    default:
        if (pUnit->pDynamicPath)
            return pUnit->pDynamicPath->nY;
        return 0;
    }
}

inline D2SkillStrc* GetHighestLevelSkill(D2UnitStrc* pUnit, int nSkillId)
{
    D2_ASSERT(pUnit);
    if (!pUnit->pSkills)
        return nullptr;
    D2SkillStrc* pSkill = pUnit->pSkills->pFirstSkill;
    if (!pSkill)
        return nullptr;
    D2SkillStrc* pHighestLevelSkill = nullptr;
    for (; pSkill; pSkill = pSkill->pNextSkill)
    {
        if (pSkill->pSkillsTxt->nSkillId == nSkillId && pSkill->bExcludeFromHighest == 0)
        {
            if (!pHighestLevelSkill)
                pHighestLevelSkill = pSkill;
            else if (pSkill->nOwnerGUID == -1)
                pHighestLevelSkill = pSkill;
            else if (pHighestLevelSkill->nOwnerGUID != -1 && pSkill->nSkillLevel > pHighestLevelSkill->nSkillLevel)
                pHighestLevelSkill = pSkill;
        }
    }
    return pHighestLevelSkill;
}

inline int GetLevelId(D2ActiveRoomStrc* pRoom)
{
    return pRoom->data->pLevel->nLevelId;
}

inline bool IsTown(int nLevelId)
{
    switch (nLevelId)
    {
    case 1:
    case 40:
    case 75:
    case 103:
    case 109:
        return true;
    }
    return false;
}

inline bool IsInTown(D2UnitStrc* pUnit)
{
    D2ActiveRoomStrc* pRoom = UNITS_GetRoom(pUnit);
    return pRoom && IsTown(GetLevelId(pRoom));
}

inline int GetStat(unsigned char nVersion, StatList* pStatList, int nStat, unsigned short nLayer)
{
    StatRecord* pRecord = sub_00000001400DD5D0(nVersion, nStat);
    if (!pRecord)
        return 0;
    return sub_000000014020BB00(pStatList, (nStat << 16) + nLayer, pRecord);
}

inline int GetStatOr(unsigned char nVersion, StatList* pStatList, int nStat, unsigned short nLayer, int nDefault)
{
    StatRecord* pRecord = sub_00000001400DD5D0(nVersion, nStat);
    if (pRecord)
    {
        const int nValue = sub_000000014020BB00(pStatList, (nStat << 16) + nLayer, pRecord);
        if (nValue)
            return nValue;
    }
    return nDefault;
}

inline int GetParam7(unsigned char nVersion, int nSkill)
{
    D2SkillsTxt* pSkillsTxt = sub_0000000140067390(nVersion, nSkill);
    return pSkillsTxt ? pSkillsTxt->nParam7 : 0;
}

inline int GetStateOwner(D2GameStrc* pGame, D2UnitStrc* pUnit, int nState)
{
    const int nOwnerGUID = pUnit->dwOwnerGUID;
    StatList* pStatList = sub_000000014020EC20(pUnit, nState);
    if (!pStatList)
        return nOwnerGUID;
    return GetStat(pGame->nItemsTxtVersion, pStatList, 202, 0);
}

inline void SetStateOwner(D2GameStrc* pGame, StatList* pStatList, int nOwnerGUID)
{
    STATLIST_SetStatValue(pGame->nItemsTxtVersion, pStatList, 202, GetStatOr(pGame->nItemsTxtVersion, pStatList, 202, 0, nOwnerGUID), 0);
}

inline D2UnitStrc* CreateBolt(D2GameStrc* pGame, int nMissile, int nSkill, int nLevel, int nOwnerGUID, D2UnitStrc* pUnit, D2UnitStrc* pTarget)
{
    if (IsInTown(pUnit) || IsInTown(pTarget))
        return nullptr;
    return sub_0000000140363CE0(pGame, pUnit, nSkill, nLevel, nOwnerGUID, nMissile, GetX(pTarget), GetY(pTarget));
}

inline void SetParam1(D2SkillStrc* pSkill, int nParam) { pSkill->nTargetGUID = nParam; }
inline void SetParam2(D2SkillStrc* pSkill, unsigned char nParam) { pSkill->nParam2 = nParam; }

// 0x00000001403FA9D0
int sub_00000001403FA9D0(D2GameStrc* pGame, D2UnitStrc* pUnit, int nSkill, int nLevel)
{
    D2SkillsTxt* pSkillsTxt = sub_0000000140067390(pGame->nItemsTxtVersion, nSkill);
    if (!pSkillsTxt)
        return 0;
    const int nMissile = pSkillsTxt->wSrvMissileA;
    if (nMissile < 0 || nMissile >= GetTables(pGame->nItemsTxtVersion)->nMissileCount
        || pSkillsTxt->wAuraState < 0 || pSkillsTxt->wAuraState >= GetTables(pGame->nItemsTxtVersion)->nStates)
        return 0;
    D2SkillStrc* pSkill = GetHighestLevelSkill(pUnit, nSkill);
    if (!pSkill)
        return 0;
    if (sub_0000000140255660(pUnit, pSkillsTxt->wAuraState) && !pSkill->nParam2)
    {
        const int nOwnerGUID = GetStateOwner(pGame, pUnit, pSkillsTxt->wAuraState);
        const int nParam1 = pSkill->nTargetGUID;
        const int nRange = GetParam7(pGame->nItemsTxtVersion, nSkill);
        D2UnitStrc* pTarget = sub_00000001403625B0(pGame, pUnit, 0, 0, nRange, 3, nParam1, nullptr);
        if (pTarget)
        {
            D2UnitStrc* pMissile = CreateBolt(pGame, nMissile, nSkill, nLevel, nOwnerGUID, pUnit, pTarget);
            if (pMissile)
            {
                MISSMODE_SrvDmgHitHandler(pGame, pMissile, pTarget, 1);
                Remove(pGame, pMissile);
                sub_000000014036F000(pUnit, pTarget, nSkill, nLevel, 0, 0, 0);
            }
            SetParam1(pSkill, pTarget->id);
        }
        else
        {
            SetParam1(pSkill, -1);
        }
    }
    else
    {
        D2CurseStrc tCurse = {};
        tCurse.pUnit = pUnit;
        tCurse.pTarget = pUnit;
        tCurse.nSkill = nSkill;
        tCurse.nSkillLevel = nLevel;
        tCurse.nDuration = sub_000000014028D240(pGame->nItemsTxtVersion, pUnit, pSkillsTxt->dwAuraLenCalc, nSkill, nLevel);
        tCurse.nStat = -1;
        tCurse.nStatValue = 0;
        tCurse.nState = pSkillsTxt->wAuraState;
        StatList* pStatList = ApplyState(&tCurse);
        if (pStatList)
        {
            STATLIST_SetStatValue(pGame->nItemsTxtVersion, pStatList, 350, nSkill, 0);
            STATLIST_SetStatValue(pGame->nItemsTxtVersion, pStatList, 351, nLevel, 0);
            SetStateOwner(pGame, pStatList, pUnit->dwOwnerGUID);
        }
    }
    SetParam2(pSkill, 0);
    return 1;
}
