#include "D2Assert.h"

struct StatList;
struct D2MissileDataStrc { char pad00[0xC]; short nSkill, nLevel; };
struct D2UnitStrc
{
    int dwUnitType, dwClassId;
    unsigned dwUnitId;
    int mode;
    D2MissileDataStrc* pMissileData;
    char pad18[0x70];
    StatList* pStatList;
    char pad90[0x58];
    int nOwnerType, nOwnerId;
    char padF0[0x38];
    unsigned secondaryFlags;
    int dwOwnerGUID;
    char pad130[0x8D];
    unsigned char nVersion;
};
struct D2GameStrc { char pad00[0x106]; unsigned char nVersion; char pad107[0x69]; int dwGameFrame; };
struct D2StatListStrc { char pad00[0x1C]; unsigned dwFlags; int nState; float fDelay; };
struct Record_1401B7560
{
    char pad00[0x80];
    int dwAuraLenCalc;
    char pad84[0x1E];
    short nAuraState;
    char padA4[0xEC];
    int dwCalc[4];
    char pad1A0[0x1C];
    int nParam2;
};
struct D2DataTablesStrc { char pad00[0x2D0]; int nStatesTxtRecordCount; };
struct D2DataTablesSlotStrc { D2DataTablesStrc* pDataTables; void* pUnused; };
extern D2DataTablesSlotStrc g_aDataTables[];   // 0x0000000141D259C0

struct Entry_14020EC20;
struct Unit_14020EC20;
struct Object_1401B5340;
struct Unit14020F2F0;
struct Unit;
struct Record;
Record_1401B7560* sub_0000000140067390(unsigned char nVersion, int nSkill);   // 0x0000000140067390
Entry_14020EC20* sub_000000014020EC20(Unit_14020EC20* pUnit, int nState);   // 0x000000014020EC20
D2StatListStrc* AllocState(unsigned int nFlags, unsigned int nExpiry, int nUnitType, unsigned int nUnitId);   // 0x000000014020D7D0
void Merge(D2UnitStrc* pUnit, D2StatListStrc* pList, int nReset);   // 0x000000014020DFF0
void sub_0000000140255AD0(D2StatListStrc* pList, void (*pfnRemove)(unsigned char, D2UnitStrc*, int, D2StatListStrc*));   // 0x0000000140255AD0
void sub_00000001402554A0(D2UnitStrc* pUnit, int nState, int bSet);   // 0x00000001402554A0
void sub_0000000140255720(Unit14020F2F0* pUnit, int nState);   // 0x0000000140255720
int sub_000000014028D240(unsigned char nVersion, Object_1401B5340* pUnit, int nCalc, int nSkillId, int nSkillLevel);   // 0x000000014028D240
void Event(D2GameStrc* pGame, D2UnitStrc* pUnit, int nType, unsigned int nFrame, void* pCallback, int nArg6, int nArg7, int nArg8);   // 0x00000001402EC000
D2UnitStrc* sub_000000014032BC80(D2GameStrc* pGame, int nType, int nGUID);   // 0x000000014032BC80
void SKILLS_RemoveStateAndRefreshPassives(unsigned char nVersion, D2UnitStrc* pUnit, int nState, D2StatListStrc* pStatList);   // 0x0000000140363150
void sub_000000014041B5C0(Unit* pUnit, StatList* pList, Record* pSkillsTxt, int nSkillId, int nSkillLevel);   // 0x000000014041B5C0

struct StatRecord;
StatRecord* sub_00000001400DD5D0(unsigned char nVersion, int nId);   // 0x00000001400DD5D0
int GetTotal(StatList* pStatList, int nKey, StatRecord* pRecord);   // 0x000000014020BB70
unsigned int sub_0000000140255660(D2UnitStrc* pUnit, int nState);   // 0x0000000140255660
void AIUTIL_ApplyTerrorCurseState(D2GameStrc* pGame, D2UnitStrc* pAttacker, D2UnitStrc* pTarget, int nSkillId, int nRange, int nDuration);   // 0x00000001403BD1C0

inline D2DataTablesStrc* DATATBLS_GetDataTables(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pDataTables;
}

inline bool DATATBLS_IsState(D2GameStrc* pGame, short nState)
{
    return nState >= 0 && nState < DATATBLS_GetDataTables(pGame->nVersion)->nStatesTxtRecordCount;
}

inline int MISSILE_GetSkill(D2UnitStrc* pUnit)
{
    if (!pUnit || pUnit->dwUnitType != 3)
        return 0;
    D2MissileDataStrc* pData = pUnit->pMissileData;
    if (!pData)
        return 0;
    return pData->nSkill;
}

inline int MISSILE_GetLevel(D2UnitStrc* pUnit)
{
    if (!pUnit || pUnit->dwUnitType != 3)
        return 0;
    D2MissileDataStrc* pData = pUnit->pMissileData;
    if (!pData)
        return 0;
    return pData->nLevel;
}

inline D2UnitStrc* SUNIT_GetOwner(D2GameStrc* pGame, D2UnitStrc* pUnit)
{
    if (!pUnit)
        return nullptr;
    if (!(pUnit->secondaryFlags & 0x400))
        return nullptr;
    return sub_000000014032BC80(pGame, pUnit->nOwnerType, pUnit->nOwnerId);
}

inline int D2_Max(int a, int b)
{
    return a < b ? b : a;
}

inline int SKILLS_EvalCalc(D2GameStrc* pGame, D2UnitStrc* pUnit, int nCalc, int nSkillId, int nSkillLevel)
{
    return sub_000000014028D240(pGame->nVersion, reinterpret_cast<Object_1401B5340*>(pUnit), nCalc, nSkillId, nSkillLevel);
}

inline D2StatListStrc* STATLIST_GetStatListFromUnitAndState(D2UnitStrc* pUnit, int nState)
{
    return reinterpret_cast<D2StatListStrc*>(sub_000000014020EC20(reinterpret_cast<Unit_14020EC20*>(pUnit), nState));
}

inline void STATLIST_SetState(D2StatListStrc* pStatList, int nState)
{
    pStatList->nState = nState;
}

inline void STATLIST_SetExpireFrame(D2StatListStrc* pStatList, int nExpireFrame)
{
    if (!pStatList)
        return;
    if (nExpireFrame > 0)
        pStatList->dwFlags |= 2;
    pStatList->fDelay = static_cast<float>(nExpireFrame);
}

__forceinline int STATLIST_UnitGetStatValue(D2UnitStrc* pUnit, int nStat)
{
    StatList* pStatList = pUnit->pStatList;
    if (!pStatList)
        return 0;
    StatRecord* pRecord = sub_00000001400DD5D0(pUnit->nVersion, nStat);
    if (!pRecord)
        return 0;
    return GetTotal(pStatList, nStat << 16, pRecord);
}

inline int SKILLS_GetParam2(D2GameStrc* pGame, int nSkillId)
{
    Record_1401B7560* pSkillsTxtRecord = sub_0000000140067390(pGame->nVersion, nSkillId);
    if (!pSkillsTxtRecord)
        return 0;
    return pSkillsTxtRecord->nParam2;
}

// 0x00000001403A2DD0
int MISSMODE_SrvHit17_Howl(D2GameStrc* pGame, D2UnitStrc* pMissile, D2UnitStrc* pUnit)
{
    const int nSkillId = MISSILE_GetSkill(pMissile);
    const int nLevel = MISSILE_GetLevel(pMissile);
    Record_1401B7560* pSkillsTxtRecord = sub_0000000140067390(pGame->nVersion, nSkillId);
    if (!pSkillsTxtRecord)
        return 1;

    D2UnitStrc* pOwner = SUNIT_GetOwner(pGame, pMissile);
    if (!pOwner)
        return 1;

    if (!pUnit || pUnit->dwUnitType != 1)
        return 0;

    if (!DATATBLS_IsState(pGame, pSkillsTxtRecord->nAuraState))
        return 1;

    if (sub_0000000140255660(pUnit, pSkillsTxtRecord->nAuraState))
        return 0;

    const int nMaxLevel = STATLIST_UnitGetStatValue(pOwner, 12) + SKILLS_GetParam2(pGame, nSkillId) + nLevel;
    if (nMaxLevel <= STATLIST_UnitGetStatValue(pUnit, 12))
        return 0;

    const int nRange = SKILLS_EvalCalc(pGame, pOwner, pSkillsTxtRecord->dwCalc[1], nSkillId, nLevel);
    const int nDuration = SKILLS_EvalCalc(pGame, pOwner, pSkillsTxtRecord->dwCalc[2], nSkillId, nLevel);
    AIUTIL_ApplyTerrorCurseState(pGame, pOwner, pUnit, 0, 0, nDuration);
    return 0;
}
