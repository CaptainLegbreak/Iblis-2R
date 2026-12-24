#include <cstdlib>
// Iblis-Codex EVENTS_HpRegen (1.14d 0x00580610, Source/D2Game/PLAYER/PlrModes.cpp), made x64.
struct StatRecord;
struct List
{
    char unk00[0x1C];
    int flags;                      // +0x1C
    int id;                         // +0x20
    char unk24[0x44];
    List* next;                     // +0x68
};
struct StatList
{
    char unk00[0x1C];
    int flags;                      // +0x1C
    char unk20[0x70];
    List* last;                     // +0xD0
    List* lastDynamic;              // +0xD8
};
struct D2GameStrc
{
    char unk00[0x106];
    unsigned char nVersion;         // +0x106
};
struct D2UnitStrc
{
    char unk00[0x88];
    StatList* stats;  // +0x88
    char unk90[0x12D];
    unsigned char nVersion;         // +0x1BD
};

StatRecord* sub_00000001400DD5D0(unsigned char nVersion, int nStat);   // 0x00000001400DD5D0
int sub_000000014020BB70(StatList* pStatList, int nLayerStat, StatRecord* pRecord);   // 0x000000014020BB70
void sub_000000014020D2B0(unsigned char nVersion, void* pStatList);   // 0x000000014020D2B0
void STATLIST_FreeStatList(unsigned char nVersion, List* pStatList);   // 0x000000014020D610
void STATLIST_SetUnitStat(D2UnitStrc* pUnit, int nStatId, int nValue, unsigned short nLayer);   // 0x000000014020E5D0
int STATLIST_GetMaxLifeFromUnit(D2UnitStrc* pUnit);   // 0x000000014020FA50
unsigned char sub_00000001403388A0(D2UnitStrc* pUnit);   // 0x00000001403388A0
void sub_000000014036EE70(D2UnitStrc* pUnit, unsigned char nValue);   // 0x000000014036EE70

inline int STATLIST_UnitGetStatValue(D2UnitStrc* pUnit, int nStatId, unsigned short nLayer)
{
    if (!pUnit)
        return 0;
    StatList* pStatList = pUnit->stats;
    if (!pStatList)
        return 0;
    StatRecord* pRecord = sub_00000001400DD5D0(pUnit->nVersion, nStatId);
    if (!pRecord)
        return 0;
    return sub_000000014020BB70(pStatList, (nStatId << 16) | nLayer, pRecord);
}

// Statlist.cpp, inlined by LTCG
inline List* STATLIST_GetStatListFromUnitAndState(D2UnitStrc* pUnit, int nState)
{
    StatList* pStatListEx = pUnit->stats;
    if (pStatListEx && pStatListEx->flags < 0)
    {
        for (List* p = pStatListEx->last; p; p = p->next)
            if (p->id == nState)
                return p;
        for (List* p = pStatListEx->lastDynamic; p; p = p->next)
            if (p->id == nState)
                return p;
    }
    return nullptr;
}

// 0x0000000140338930
int EVENTS_HpRegen(D2GameStrc* pGame, D2UnitStrc* pUnit)
{
    const int nHpRegen = STATLIST_UnitGetStatValue(pUnit, 74, 0);
    if (!nHpRegen)
        return 1;

    int nLife = STATLIST_UnitGetStatValue(pUnit, 6, 0);
    const int nMaxHp = STATLIST_GetMaxLifeFromUnit(pUnit);
    nLife += nHpRegen;
    if (nLife > nMaxHp)
    {
        nLife = nMaxHp;
        List* pHealthPotStatList = STATLIST_GetStatListFromUnitAndState(pUnit, 100);
        if (pHealthPotStatList)
        {
            sub_000000014020D2B0(pUnit->nVersion, pHealthPotStatList);
            if (pHealthPotStatList->flags >= 0)
                STATLIST_FreeStatList(pGame->nVersion, pHealthPotStatList);
        }
    }

    if (nLife < 0x100)
        nLife = 0x100;

    STATLIST_SetUnitStat(pUnit, 6, nLife, 0);

    const unsigned char nLastSentHpPct = STATLIST_UnitGetStatValue(pUnit, 352, 0);
    const unsigned char nHpPct = sub_00000001403388A0(pUnit);

    if (abs(nLastSentHpPct - nHpPct) > 4)
    {
        sub_000000014036EE70(pUnit, nHpPct);
        STATLIST_SetUnitStat(pUnit, 352, nHpPct, 0);
    }
    return 1;
}
