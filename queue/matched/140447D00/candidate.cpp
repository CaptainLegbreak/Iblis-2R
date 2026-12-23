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
    char unk0x0000[0x1298];
    int nStatCount;                         // 0x1298
};
struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};
extern D2DataTablesSlotStrc g_aDataTables[];   // 0x0000000141E14C40

inline D2DataTablesStrc* DATATBLS_GetDataTables(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pDataTables;
}

struct Record_1401B7560;
Record_1401B7560* sub_000000014006CD90(unsigned char nVersion, int nSkill);   // 0x000000014006CD90
struct Object_1402019A0;
int sub_00000001402C1610(unsigned char version, Object_1402019A0* pUnit, int nCalc, int nSkillId, int nLevel);   // 0x00000001402C1610
struct Unit_140254A60;
struct Entry_140254A60;
Entry_140254A60* sub_0000000140254A60(Unit_140254A60* pUnit, int nState);   // 0x0000000140254A60
D2StatListStrc* AllocState(unsigned int nFlags, unsigned int nExpiry, int nUnitType, unsigned int nUnitId);   // 0x0000000140253420
void sub_0000000140255AD0(D2StatListStrc* pList, void(*)(D2UnitStrc*,int,D2StatListStrc*));   // 0x0000000140255AD0
void sub_00000001400C5A40(void* p1, void* p2, int n3);   // 0x00000001400C5A40
void Merge(D2UnitStrc* pUnit, D2StatListStrc* pList, int nReset);   // 0x0000000140253E30
struct StatList;
int STATLIST_SetStatValue(unsigned char nVersion, StatList* pStatList, int nStat, int nValue, unsigned short nLayer);   // 0x0000000140254220
struct StatList;
void sub_0000000140254130(unsigned char nVersion, StatList* pStatList, int nStat, int nValue, unsigned short nLayer);   // 0x0000000140254130
void Event(D2GameStrc* pGame, D2UnitStrc* pUnit, int nEvent, unsigned int nFrame, void* pCallback, int nArg6, int nArg7, int nArg8);   // 0x0000000140336310
StatRecord* sub_00000001400F94C0(unsigned char nVersion, int nId);   // 0x00000001400F94C0
struct StatList;
int sub_0000000140250EA0(StatList* pStatList, int nKey, StatRecord* pRecord);   // 0x0000000140250EA0
void sub_000000014029D1C0(D2UnitStrc* pUnit, int nState, int nOn);   // 0x000000014029D1C0
struct Unit140255130;
void Gfx(Unit140255130* pUnit, int nState);   // 0x000000014029D440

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
    StatRecord* pRecord = sub_00000001400F94C0(nVersion, nStat);
    if (!pRecord)
        return 0;
    return sub_0000000140250EA0(reinterpret_cast<StatList*>(pStatList), nStat << 16 | nLayer, pRecord);
}

// Puts a skill's stacking state on a unit, or renews it: the count goes up to three, and each step adds the skill's stat.
// 0x0000000140447D00
int sub_0000000140447D00(D2GameStrc* pGame, D2UnitStrc* pUnit, int nSkillId, int nSkillLevel, int nState, int nCountStat)
{
    D2SkillsTxt* pSkillsTxt = reinterpret_cast<D2SkillsTxt*>(sub_000000014006CD90(pGame->nItemsTxtVersion, nSkillId));
    if (!pSkillsTxt)
        return 0;
    const int nLength = sub_00000001402C1610(pGame->nItemsTxtVersion, reinterpret_cast<Object_1402019A0*>(pUnit), pSkillsTxt->dwAuraLenCalc, nSkillId, nSkillLevel);
    int nExpireFrame = pGame->dwGameFrame;
    nExpireFrame += nLength;
    D2StatListStrc* pStatList = reinterpret_cast<D2StatListStrc*>(sub_0000000140254A60(reinterpret_cast<Unit_140254A60*>(pUnit), nState));
    if (!pStatList)
    {
        pStatList = AllocState(2, nExpireFrame, UNITS_GetUnitType(pUnit), UNITS_GetUnitId(pUnit));
        if (!pStatList)
            return 0;
        pStatList->nState = nState;
        sub_0000000140255AD0(pStatList, reinterpret_cast<void(*)(D2UnitStrc*,int,D2StatListStrc*)>(reinterpret_cast<void (*)(unsigned char, D2UnitStrc*, int, D2StatListStrc*)>(sub_00000001400C5A40)));
        Merge(pUnit, pStatList, 1);
        STATLIST_SetStatValue(pGame->nItemsTxtVersion, reinterpret_cast<StatList*>(pStatList), 350, nSkillId, 0);
        STATLIST_SetStatValue(pGame->nItemsTxtVersion, reinterpret_cast<StatList*>(pStatList), 351, nSkillLevel, 0);
    }
    STATLIST_SetExpireFrame(pStatList, nExpireFrame);
    Event(pGame, pUnit, 12, nExpireFrame, nullptr, 0, 0, 0);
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
            const int nValue = sub_00000001402C1610(pGame->nItemsTxtVersion, reinterpret_cast<Object_1402019A0*>(pUnit), pSkillsTxt->dwAuraStatCalc[1], nSkillId, nSkillLevel);
            sub_0000000140254130(pGame->nItemsTxtVersion, reinterpret_cast<StatList*>(pStatList), nAuraStat, nValue, 0);
        }
        sub_000000014029D1C0(pUnit, nState, 1);
        Gfx(reinterpret_cast<Unit140255130*>(pUnit), nState);
    }
    return 1;
}
