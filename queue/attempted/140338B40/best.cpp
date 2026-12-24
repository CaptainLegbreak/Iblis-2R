// Iblis-Codex EVENTS_ManaRegen (1.14d 0x005806F0, Source/D2Game/PLAYER/PlrModes.cpp), made x64.
#include "D2Assert.h"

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
    char unkE0[0xA50];
    unsigned int aStateFlags[8];    // +0xB30
};
struct D2GameStrc
{
    char unk00[0x106];
    unsigned char nVersion;         // +0x106
};
struct D2UnitStrc
{
    int dwUnitType;                 // +0x00
    int dwClassId;                  // +0x04
    char unk08[0x80];
    StatList* stats;                // +0x88
    char unk90[0x12D];
    unsigned char nVersion;         // +0x1BD
};
struct Record_14006E750
{
    char unk00[0x36];
    unsigned char nManaRegen;       // +0x36
};
struct D2DataTablesStrc
{
    char unk00[0x2D0];
    int nStatesTxtRecordCount;      // +0x2D0
};
struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;
    void* pUnused;
};

extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141D259C0

Record_14006E750* sub_000000014006E750(unsigned char nVersion, int nId);   // 0x000000014006E750
StatRecord* sub_00000001400DD5D0(unsigned char nVersion, int nStat);   // 0x00000001400DD5D0
int sub_000000014020BB70(StatList* pStatList, int nLayerStat, StatRecord* pRecord);   // 0x000000014020BB70
void sub_000000014020D2B0(unsigned char nVersion, void* pStatList);   // 0x000000014020D2B0
void STATLIST_FreeStatList(unsigned char nVersion, List* pStatList);   // 0x000000014020D610
void sub_000000014020E6B0(D2UnitStrc* pUnit, int nStat, int nValue);   // 0x000000014020E6B0
int STATLIST_GetMaxManaFromUnit(D2UnitStrc* pUnit);   // 0x000000014020FAB0

// Statlist.cpp, inlined by LTCG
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

// DataTbls.cpp, inlined by LTCG
inline D2DataTablesStrc* DATATBLS_GetDataTables(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pDataTables;
}

// States.cpp, inlined by LTCG
inline int STATES_CheckState(D2UnitStrc* pUnit, int nState)
{
    switch (pUnit->dwUnitType)
    {
    case 0:
    case 1:
    case 3:
        if (DATATBLS_GetDataTables(pUnit->nVersion)->nStatesTxtRecordCount > nState)
        {
            StatList* pStatList = pUnit->stats;
            return pStatList && pStatList->flags < 0 && (pStatList->aStateFlags[nState >> 5] & (1 << (nState & 31))) != 0;
        }
    default:
        return 0;
    }
}

// DataTbls.cpp (0x00000001400F5E80), inlined by LTCG
inline int DATATBLS_ApplyRatio(int nValue, int nMultiplier, int nDivisor)
{
    if (!nDivisor)
    {
        return 0;
    }

    if (nValue > 0x100000)
    {
        if (nDivisor > (nValue >> 4))
        {
            return static_cast<int>(static_cast<long long>(nValue) * nMultiplier / nDivisor);
        }
        return nMultiplier * (nValue / nDivisor);
    }

    if (nMultiplier > 0x10000)
    {
        if (nDivisor > (nMultiplier >> 4))
        {
            return static_cast<int>(static_cast<long long>(nValue) * nMultiplier / nDivisor);
        }
        return nValue * (nMultiplier / nDivisor);
    }

    return nValue * nMultiplier / nDivisor;
}

// 0x0000000140338B40
bool EVENTS_ManaRegen(D2GameStrc* pGame, D2UnitStrc* pUnit)
{
    if (!pUnit)
        return false;

    const int nMana = STATLIST_UnitGetStatValue(pUnit, 8, 0);
    const int nMaxMana = STATLIST_GetMaxManaFromUnit(pUnit);

    int nManaRecovery = 0;
    if (!STATES_CheckState(pUnit, 85))
    {
        Record_14006E750* pCharStatsTxtRecord = sub_000000014006E750(pGame->nVersion, pUnit->dwClassId);
        if (!pCharStatsTxtRecord)
            return false;

        int nManaRegen = 25 * pCharStatsTxtRecord->nManaRegen;
        if (!nManaRegen)
            nManaRegen = 7500;

        int nManaMultiplier = nMaxMana / nManaRegen;
        if (nManaMultiplier < 1)
            nManaMultiplier = 1;

        nManaRecovery = DATATBLS_ApplyRatio(nManaMultiplier, STATLIST_UnitGetStatValue(pUnit, 27, 0) + 100, 100);
    }

    nManaRecovery += STATLIST_UnitGetStatValue(pUnit, 26, 0);
    if (nMaxMana <= nMana && nManaRecovery > 0)
    {
        List* pManaPotStatList = STATLIST_GetStatListFromUnitAndState(pUnit, 106);
        if (pManaPotStatList)
        {
            sub_000000014020D2B0(pUnit->nVersion, pManaPotStatList);
            if (pManaPotStatList->flags >= 0)
                STATLIST_FreeStatList(pGame->nVersion, pManaPotStatList);
        }
    }

    if (nManaRecovery > nMaxMana - nMana)
        nManaRecovery = nMaxMana - nMana;

    if (nManaRecovery < -nMana)
        nManaRecovery = -nMana;

    if (nManaRecovery)
        sub_000000014020E6B0(pUnit, 8, nManaRecovery);

    return true;
}
