#include "D2Assert.h"

struct D2GameStrc
{
    char unk0x00[0x106];
    unsigned char nItemsTxtVersion;         // 0x106
    char unk0x107[0x69];
    int dwGameFrame;                        // 0x170
};
struct D2MissileDataStrc
{
    char unk0x00[0x30];
    int nLinkedType;                        // 0x30
// The pair at 0x20 is the source; what this second pair is called is not known.
    int nLinkedId;                          // 0x34
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    int dwUnitId;                           // 0x008
    int dwMode;                             // 0x00C
    D2MissileDataStrc* pMissileData;        // 0x010
};
struct D2StatListStrc
{
    char unk0x00[0x1C];
    unsigned int dwFlags;                   // 0x1C
    int nState;                             // 0x20
    float fDelay;                     // 0x24
};
struct Record_1401B7560
{
    char unk0x00[0xA2];
    short nAuraState;                 // 0xA2
};
struct D2DataTablesStrc
{
    char unk0x00[0x298];
    int nStatesTxtRecordCount;              // 0x298
};
struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};
extern D2DataTablesSlotStrc g_aDataTables[];   // 0x0000000141D259C0

inline D2DataTablesStrc* DATATBLS_GetDataTables(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pDataTables;
}

struct MissileParams
{
    unsigned int dwFlags;                   // 0x00
    D2UnitStrc* pOwner;                     // 0x08
    D2UnitStrc* pOrigin;                    // 0x10
    D2UnitStrc* pTarget;                    // 0x18
    int nMissile;                           // 0x20
    int nX;                                 // 0x24
    int nY;                                 // 0x28
    int nTargetX;                           // 0x2C
    int nTargetY;                           // 0x30
    int nGfxArg;                            // 0x34
    int nVelocity;                          // 0x38
    int nSkill;                             // 0x3C
    int nSkillLevel;                        // 0x40
    int nLoops;                             // 0x44
    char unk0x48[0x14];
    int nFrames;                            // 0x5C
    char unk0x60[0x8];
    int nCastId;                            // 0x68
    char unk0x6C[0x4];
    int nInitFunc;                          // 0x70
    int nInitArg;                           // 0x74
    char unk0x78[0x20];
};
struct Entry_14020EC20;
struct Unit_14020EC20;
Record_1401B7560* sub_0000000140067390(unsigned char nVersion, int nSkill);   // 0x0000000140067390
Entry_14020EC20* sub_000000014020EC20(Unit_14020EC20* pUnit, int nState);   // 0x000000014020EC20
D2StatListStrc* FOG_AllocPool(unsigned int nFlags, unsigned int nExpiry, int nUnitType, unsigned int nUnitId);   // 0x000000014020D7D0
void Merge(D2UnitStrc* pUnit, D2StatListStrc* pList, int nReset);   // 0x000000014020DFF0
// Notes what to call when the list's state ends.
template <class T> static __forceinline void SetRemove_140255AD0(D2StatListStrc* pList, T* pfnRemove) { *reinterpret_cast<T**>(reinterpret_cast<char*>(pList) + 0x80) = pfnRemove; }
void sub_00000001402554A0(D2UnitStrc* pUnit, int nState, int bSet);   // 0x00000001402554A0
struct StatList;
void SKILLS_RemoveStateAndRefreshPassives(unsigned char nVersion, D2UnitStrc* pUnit, int nState, StatList* pStatList);   // 0x0000000140363150
void EVENT_ScheduleTimer(D2GameStrc* pGame, D2UnitStrc* pUnit, int nType, unsigned int nFrame, void* pCallback, int nArg6, int nArg7, int nArg8);   // 0x00000001402EC000
struct D2MissileStrc;
D2UnitStrc* Create(D2GameStrc* pGame, D2MissileStrc* pParams);   // 0x00000001403AEEA0
int sub_00000001403FDFD0(D2UnitStrc* pUnit, int nSkillId);   // 0x00000001403FDFD0
struct Unit;
struct StatList;
struct Record;
void sub_000000014041B5C0(Unit* pUnit, StatList* pList, Record* pSkillsTxt, int nSkillId, int nSkillLevel);   // 0x000000014041B5C0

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

inline void STATLIST_SetState(D2StatListStrc* pStatList, int nState)
{
    pStatList->nState = nState;
}

inline void STATLIST_SetExpireFrame(D2StatListStrc* pStatList, int nExpireFrame)
{
    if (nExpireFrame > 0)
        pStatList->dwFlags |= 2;
    pStatList->fDelay = static_cast<float>(nExpireFrame);
}

inline int* MISSILE_GetSourceTypePointer(D2UnitStrc* pMissile)
{
    if (pMissile->dwUnitType != 3 || !pMissile->pMissileData)
        return nullptr;
    return &pMissile->pMissileData->nLinkedType;
}

inline int* MISSILE_GetSourceIdPointer(D2UnitStrc* pMissile)
{
    if (pMissile->dwUnitType != 3 || !pMissile->pMissileData)
        return nullptr;
    return &pMissile->pMissileData->nLinkedId;
}

inline void MISSILE_SetSourceType(D2UnitStrc* pMissile, int nType)
{
    int* pType = MISSILE_GetSourceTypePointer(pMissile);
    if (pType)
        *pType = nType;
}

inline void MISSILE_SetSourceId(D2UnitStrc* pMissile, int nId)
{
    int* pId = MISSILE_GetSourceIdPointer(pMissile);
    if (pId)
        *pId = nId;
}

__forceinline void SKILLS_ApplyStateWithMissile(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pTarget, int nFrames, int nSkillId, int nSkillLevel, int nCastId)
{
    Record_1401B7560* pSkillsTxt = sub_0000000140067390(pGame->nItemsTxtVersion, nSkillId);
    if (!pSkillsTxt || pSkillsTxt->nAuraState < 0 || pSkillsTxt->nAuraState > DATATBLS_GetDataTables(pGame->nItemsTxtVersion)->nStatesTxtRecordCount)
        return;
    const int nExpireFrame = pGame->dwGameFrame + nFrames;
    if (sub_000000014020EC20(reinterpret_cast<Unit_14020EC20*>(pTarget), pSkillsTxt->nAuraState))
        return;
    D2StatListStrc* pStatList = FOG_AllocPool(2, nExpireFrame, UNITS_GetUnitType(pTarget), UNITS_GetUnitId(pTarget));
    if (!pStatList)
        return;
    STATLIST_SetState(pStatList, pSkillsTxt->nAuraState);
    SetRemove_140255AD0(pStatList, reinterpret_cast<void(*)(D2UnitStrc*, int, D2StatListStrc*)>(reinterpret_cast<void(*)(unsigned char, D2UnitStrc*, int, D2StatListStrc*)>(SKILLS_RemoveStateAndRefreshPassives)));
    Merge(pTarget, pStatList, 1);
    sub_00000001402554A0(pTarget, pSkillsTxt->nAuraState, 1);
    STATLIST_SetExpireFrame(pStatList, nExpireFrame);
    EVENT_ScheduleTimer(pGame, pTarget, 12, nExpireFrame, nullptr, 0, 0, 0);
    sub_000000014041B5C0(reinterpret_cast<Unit*>(pUnit), reinterpret_cast<StatList*>(pStatList), reinterpret_cast<Record*>(pSkillsTxt), nSkillId, nSkillLevel);
    if (!sub_0000000140067390(pGame->nItemsTxtVersion, nSkillId))
        return;
    const int nMissileId = sub_00000001403FDFD0(pUnit, nSkillId);
    if (nMissileId <= 0)
        return;
    MissileParams tParams = {};
    tParams.dwFlags = 0x8000;
    tParams.pOwner = pTarget;
    tParams.pOrigin = pTarget;
    tParams.nMissile = nMissileId;
    tParams.nSkill = nSkillId;
    tParams.nSkillLevel = nSkillLevel;
    tParams.nCastId = nCastId;
    tParams.nFrames = nFrames;
    D2UnitStrc* pMissile = Create(pGame, reinterpret_cast<D2MissileStrc*>(&tParams));
    if (pMissile)
    {
        MISSILE_SetSourceType(pMissile, UNITS_GetUnitType(pUnit));
        MISSILE_SetSourceId(pMissile, UNITS_GetUnitId(pUnit));
    }
}

// Gives the target the skill's state for nFrames frames with the skill's stats, and a missile of the skill that stays with it.
// 0x000000014041CA70
int sub_000000014041CA70(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pTarget, int nFrames, int nSkillId, int nSkillLevel, int nCastId)
{
    if (nSkillLevel <= 0)
        return 0;
    SKILLS_ApplyStateWithMissile(pGame, pUnit, pTarget, nFrames, nSkillId, nSkillLevel, nCastId);
    return 1;
}
