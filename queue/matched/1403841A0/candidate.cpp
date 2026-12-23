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
    char unk20[0xB0];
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

StatRecord* sub_00000001400F94C0(unsigned char nVersion, int nStat);   // 0x00000001400F94C0
int sub_0000000140250F10(StatList* pStatList, int nLayerStat, StatRecord* pRecord);   // 0x0000000140250F10
void sub_0000000140252850(unsigned char nVersion, void* pStatList);   // 0x0000000140252850
void STATLIST_FreeStatList(unsigned char nVersion, List* pStatList);   // 0x0000000140253270
void STATLIST_SetUnitStat(D2UnitStrc* pUnit, int nStatId, int nValue, unsigned short nLayer);   // 0x0000000140254410
int STATLIST_GetMaxLifeFromUnit(D2UnitStrc* pUnit);   // 0x0000000140256210
unsigned char sub_0000000140384110(D2UnitStrc* pUnit);   // 0x0000000140384110
void sub_00000001403BABA0(D2UnitStrc* pUnit, unsigned char nValue);   // 0x00000001403BABA0

inline int STATLIST_UnitGetStatValue(D2UnitStrc* pUnit, int nStatId, unsigned short nLayer)
{
    if (!pUnit)
        return 0;
    StatList* pStatList = pUnit->stats;
    if (!pStatList)
        return 0;
    StatRecord* pRecord = sub_00000001400F94C0(pUnit->nVersion, nStatId);
    if (!pRecord)
        return 0;
    return sub_0000000140250F10(pStatList, (nStatId << 16) | nLayer, pRecord);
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

// 0x00000001403841A0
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
            sub_0000000140252850(pUnit->nVersion, pHealthPotStatList);
            if (pHealthPotStatList->flags >= 0)
                STATLIST_FreeStatList(pGame->nVersion, pHealthPotStatList);
        }
    }

    if (nLife < 0x100)
        nLife = 0x100;

    STATLIST_SetUnitStat(pUnit, 6, nLife, 0);

    const unsigned char nLastSentHpPct = STATLIST_UnitGetStatValue(pUnit, 352, 0);
    const unsigned char nHpPct = sub_0000000140384110(pUnit);

    if (abs(nLastSentHpPct - nHpPct) > 4)
    {
        sub_00000001403BABA0(pUnit, nHpPct);
        STATLIST_SetUnitStat(pUnit, 352, nHpPct, 0);
    }
    return 1;
}
