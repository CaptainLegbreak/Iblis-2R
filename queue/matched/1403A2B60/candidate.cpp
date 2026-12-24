#include "D2Assert.h"

struct D2MissileDataStrc { char pad00[0xC]; short nSkill, nLevel; };
struct D2UnitStrc
{
    int dwUnitType, dwClassId;
    unsigned dwUnitId;
    D2MissileDataStrc* pMissileData;
    char pad18[0xD0];
    int nOwnerType, nOwnerId;
    char padF0[0x38];
    unsigned secondaryFlags;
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
};
struct D2DataTablesStrc { char pad00[0x298]; int nStatesTxtRecordCount; };
struct D2DataTablesSlotStrc { D2DataTablesStrc* pDataTables; void* pUnused; };
extern D2DataTablesSlotStrc g_aDataTables[];   // 0x0000000141D259C0

struct Entry_14020EC20;
struct Unit_14020EC20;
struct Object_1401B5340;
struct Unit14020F2F0;
struct Unit;
struct StatList;
struct Record;
Record_1401B7560* sub_0000000140067390(unsigned char nVersion, int nSkill);   // 0x0000000140067390
Entry_14020EC20* sub_000000014020EC20(Unit_14020EC20* pUnit, int nState);   // 0x000000014020EC20
D2StatListStrc* FOG_AllocPool(unsigned int nFlags, unsigned int nExpiry, int nUnitType, unsigned int nUnitId);   // 0x000000014020D7D0
void Merge(D2UnitStrc* pUnit, D2StatListStrc* pList, int nReset);   // 0x000000014020DFF0
struct StatListCallback_140255AD0
{
    char unk0x00[0x80];
    void* pfnOnRemove;                      // 0x80
};
template<class List, class Callback>
inline void STATLIST_SetRemoveCallback(List* pList, Callback pfnRemove)
{
    reinterpret_cast<StatListCallback_140255AD0*>(pList)->pfnOnRemove = reinterpret_cast<void*>(pfnRemove);
}
void sub_00000001402554A0(D2UnitStrc* pUnit, int nState, int bSet);   // 0x00000001402554A0
void sub_0000000140255720(Unit14020F2F0* pUnit, int nState);   // 0x0000000140255720
int sub_000000014028D240(unsigned char nVersion, Object_1401B5340* pUnit, int nCalc, int nSkillId, int nSkillLevel);   // 0x000000014028D240
void EVENT_ScheduleTimer(D2GameStrc* pGame, D2UnitStrc* pUnit, int nType, unsigned int nFrame, void* pCallback, int nArg6, int nArg7, int nArg8);   // 0x00000001402EC000
D2UnitStrc* sub_000000014032BC80(D2GameStrc* pGame, int nType, int nGUID);   // 0x000000014032BC80
void SKILLS_RemoveStateAndRefreshPassives(unsigned char nVersion, D2UnitStrc* pUnit, int nState, StatList* pStatList);   // 0x0000000140363150
void sub_000000014041B5C0(Unit* pUnit, StatList* pList, Record* pSkillsTxt, int nSkillId, int nSkillLevel);   // 0x000000014041B5C0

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

inline int UNITS_GetUnitType(const D2UnitStrc* pUnit)
{
    if (!pUnit)
        return 6;
    return pUnit->dwUnitType;
}

inline unsigned int UNITS_GetUnitId(const D2UnitStrc* pUnit)
{
    if (!pUnit)
        return -1;
    return pUnit->dwUnitId;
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

// 0x00000001403A2B60
int MISSMODE_SrvHit16_SpiderGoo_VinesTrail_VinesWither(D2GameStrc* pGame, D2UnitStrc* pMissile, D2UnitStrc* pUnit)
{
    const int nSkillId = MISSILE_GetSkill(pMissile);
    const int nLevel = MISSILE_GetLevel(pMissile);
    Record_1401B7560* pSkillsTxtRecord = sub_0000000140067390(pGame->nVersion, nSkillId);
    if (!pSkillsTxtRecord)
        return 1;

    D2UnitStrc* pOwner = SUNIT_GetOwner(pGame, pMissile);
    if (!pOwner)
        return 1;
    if (!pUnit)
        return 0;
    if (!DATATBLS_IsState(pGame, pSkillsTxtRecord->nAuraState))
        return 1;

    const int nLength = D2_Max(SKILLS_EvalCalc(pGame, pOwner, pSkillsTxtRecord->dwCalc[3], nSkillId, nLevel), 5);
    D2StatListStrc* pStatList = STATLIST_GetStatListFromUnitAndState(pUnit, pSkillsTxtRecord->nAuraState);
    if (!pStatList)
    {
        D2StatListStrc* pNewStatList = FOG_AllocPool(2, nLength + pGame->dwGameFrame, UNITS_GetUnitType(pOwner), UNITS_GetUnitId(pOwner));
        if (!pNewStatList)
            return 1;
        STATLIST_SetState(pNewStatList, pSkillsTxtRecord->nAuraState);
        STATLIST_SetRemoveCallback(pNewStatList, reinterpret_cast<void(*)(D2UnitStrc*, int, D2StatListStrc*)>(SKILLS_RemoveStateAndRefreshPassives));
        Merge(pUnit, pNewStatList, 1);
        sub_00000001402554A0(pUnit, pSkillsTxtRecord->nAuraState, 1);
    }

    sub_000000014041B5C0(reinterpret_cast<Unit*>(pUnit), reinterpret_cast<StatList*>(pStatList), reinterpret_cast<Record*>(pSkillsTxtRecord), nSkillId, nLevel);
    sub_0000000140255720(reinterpret_cast<Unit14020F2F0*>(pUnit), pSkillsTxtRecord->nAuraState);
    STATLIST_SetExpireFrame(pStatList, nLength + pGame->dwGameFrame);
    EVENT_ScheduleTimer(pGame, pUnit, 12, nLength + pGame->dwGameFrame, nullptr, 0, 0, 0);
    return 0;
}
