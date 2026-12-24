#include "D2Assert.h"

struct D2GameStrc
{
    char unk0x00[0x106];
    unsigned char nItemsTxtVersion;         // 0x106
    char unk0x107[0x69];
    int dwGameFrame;                        // 0x170
};
struct StatRecord;
struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    char unk0x04[0x4];
    int dwUnitId;                           // 0x08
};
struct D2StatListStrc
{
    char unk0x00[0x1C];
    unsigned int dwFlags;                   // 0x1C
    int nState;                             // 0x20
    float fDelay;                    // 0x24
};
struct D2SkillsTxt
{
    char unk0x00[0x74];
    short wAuraStat[6];                     // 0x74
    unsigned int dwAuraLenCalc;             // 0x80
    char unk0x84[0x4];
    unsigned int dwAuraStatCalc[6];         // 0x88
};
struct D2DataTablesStrc
{
    char unk0x0000[0x1260];
    int nStatCount;                         // 0x1260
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

struct Record_1401B7560;
Record_1401B7560* sub_0000000140067390(unsigned char nVersion, int nSkill);   // 0x0000000140067390
struct Object_1401B5340;
int sub_000000014028D240(unsigned char version, Object_1401B5340* pUnit, int nCalc, int nSkillId, int nLevel);   // 0x000000014028D240
struct Unit_14020EC20;
struct Entry_14020EC20;
Entry_14020EC20* sub_000000014020EC20(Unit_14020EC20* pUnit, int nState);   // 0x000000014020EC20
D2StatListStrc* FOG_AllocPool(unsigned int nFlags, unsigned int nExpiry, int nUnitType, unsigned int nUnitId);   // 0x000000014020D7D0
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
void sub_00000001400AE520(void* p1, void* p2, int n3);   // 0x00000001400AE520
void Merge(D2UnitStrc* pUnit, D2StatListStrc* pList, int nReset);   // 0x000000014020DFF0
struct StatList;
int STATLIST_SetStatValue(unsigned char nVersion, StatList* pStatList, int nStat, int nValue, unsigned short nLayer);   // 0x000000014020E3E0
struct StatList;
void STATLIST_AddStat(unsigned char nVersion, StatList* pStatList, int nStat, int nValue, unsigned short nLayer);   // 0x000000014020E2F0
void EVENT_ScheduleTimer(D2GameStrc* pGame, D2UnitStrc* pUnit, int nEvent, unsigned int nFrame, void* pCallback, int nArg6, int nArg7, int nArg8);   // 0x00000001402EC000
StatRecord* sub_00000001400DD5D0(unsigned char nVersion, int nId);   // 0x00000001400DD5D0
struct StatList;
int sub_000000014020BB00(StatList* pStatList, int nKey, StatRecord* pRecord);   // 0x000000014020BB00
void sub_00000001402554A0(D2UnitStrc* pUnit, int nState, int nOn);   // 0x00000001402554A0
struct Unit14020F2F0;
void Gfx(Unit14020F2F0* pUnit, int nState);   // 0x0000000140255720

inline bool DATATBLS_IsStat(D2GameStrc* pGame, short nStat)
{
    return nStat >= 0 && nStat < DATATBLS_GetDataTables(pGame->nItemsTxtVersion)->nStatCount;
}

inline int UNITS_GetUnitType(D2UnitStrc* pUnit)
{
    if (!pUnit)
        return 6;
    return pUnit->dwUnitType;
}

inline unsigned int UNITS_GetUnitId(D2UnitStrc* pUnit)
{
    if (!pUnit)
        return -1;
    return pUnit->dwUnitId;
}

inline void STATLIST_SetExpireFrame(D2StatListStrc* pStatList, int nExpireFrame)
{
    if (nExpireFrame > 0)
        pStatList->dwFlags |= 2;
    pStatList->fDelay = static_cast<float>(nExpireFrame);
}

inline int STATLIST_GetStatValue(unsigned char nVersion, D2StatListStrc* pStatList, int nStat, unsigned short nLayer)
{
    StatRecord* pRecord = sub_00000001400DD5D0(nVersion, nStat);
    if (!pRecord)
        return 0;
    return sub_000000014020BB00(reinterpret_cast<StatList*>(pStatList), nStat << 16 | nLayer, pRecord);
}

// Puts a skill's stacking state on a unit, or renews it: the count goes up to three, and each step adds the skill's stat.
// 0x00000001403FC6F0
int sub_00000001403FC6F0(D2GameStrc* pGame, D2UnitStrc* pUnit, int nSkillId, int nSkillLevel, int nState, int nCountStat)
{
    D2SkillsTxt* pSkillsTxt = reinterpret_cast<D2SkillsTxt*>(sub_0000000140067390(pGame->nItemsTxtVersion, nSkillId));
    if (!pSkillsTxt)
        return 0;
    const int nLength = sub_000000014028D240(pGame->nItemsTxtVersion, reinterpret_cast<Object_1401B5340*>(pUnit), pSkillsTxt->dwAuraLenCalc, nSkillId, nSkillLevel);
    int nExpireFrame = pGame->dwGameFrame;
    nExpireFrame += nLength;
    D2StatListStrc* pStatList = reinterpret_cast<D2StatListStrc*>(sub_000000014020EC20(reinterpret_cast<Unit_14020EC20*>(pUnit), nState));
    if (!pStatList)
    {
        pStatList = FOG_AllocPool(2, nExpireFrame, UNITS_GetUnitType(pUnit), UNITS_GetUnitId(pUnit));
        if (!pStatList)
            return 0;
        pStatList->nState = nState;
        STATLIST_SetRemoveCallback(pStatList, reinterpret_cast<void(*)(D2UnitStrc*,int,D2StatListStrc*)>(reinterpret_cast<void (*)(unsigned char, D2UnitStrc*, int, D2StatListStrc*)>(sub_00000001400AE520)));
        Merge(pUnit, pStatList, 1);
        STATLIST_SetStatValue(pGame->nItemsTxtVersion, reinterpret_cast<StatList*>(pStatList), 350, nSkillId, 0);
        STATLIST_SetStatValue(pGame->nItemsTxtVersion, reinterpret_cast<StatList*>(pStatList), 351, nSkillLevel, 0);
    }
    STATLIST_SetExpireFrame(pStatList, nExpireFrame);
    EVENT_ScheduleTimer(pGame, pUnit, 12, nExpireFrame, nullptr, 0, 0, 0);
    const int nCount = STATLIST_GetStatValue(pGame->nItemsTxtVersion, pStatList, nCountStat, 0);
    int nNewCount = nCount + 1;
    if (nNewCount > 3)
        nNewCount = 3;
    if (nCount != nNewCount)
    {
        STATLIST_SetStatValue(pGame->nItemsTxtVersion, reinterpret_cast<StatList*>(pStatList), nCountStat, nNewCount, 0);
        const short nAuraStat = pSkillsTxt->wAuraStat[1];
        if (DATATBLS_IsStat(pGame, nAuraStat))
        {
            const int nValue = sub_000000014028D240(pGame->nItemsTxtVersion, reinterpret_cast<Object_1401B5340*>(pUnit), pSkillsTxt->dwAuraStatCalc[1], nSkillId, nSkillLevel);
            STATLIST_AddStat(pGame->nItemsTxtVersion, reinterpret_cast<StatList*>(pStatList), nAuraStat, nValue, 0);
        }
        sub_00000001402554A0(pUnit, nState, 1);
        Gfx(reinterpret_cast<Unit14020F2F0*>(pUnit), nState);
    }
    return 1;
}
