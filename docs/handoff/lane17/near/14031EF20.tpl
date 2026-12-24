#include "D2Assert.h"

struct D2StatListStrc
{
    char p00[0x1C];
    int nFlags;                             // 0x1C
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    unsigned int dwClassId;                 // 0x04
    char p08[0x80];
    D2StatListStrc* stats;                  // 0x88
    char p90[0x12D];
    unsigned char tableIndex;               // 0x1BD
};
struct D2GameStrc
{
    char p00[0x106];
    unsigned char nItemsTxtVersion;         // 0x106
};
struct Triple_140298E50
{
    double a;                               // 0x00
    double b;                               // 0x08
    double c;                               // 0x10
};
int sub_00000001402385C0(D2UnitStrc* pUnit, unsigned char nForm, int bFlag);   // 0x00000001402385C0
void sub_0000000140298E50(unsigned char nVersion, unsigned int nId, void* pUnused, Triple_140298E50* pOut);   // 0x0000000140298E50
struct Tables_1402D5460
{
    char p00[0x2D0];
    int nStates;                            // 0x2D0
};
struct D2DataTablesSlotStrc
{
    Tables_1402D5460* pDataTables;
    void* unused;
};
extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141D259C0

__forceinline Tables_1402D5460* GetTables(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pDataTables;
}

inline unsigned char GetVersion(D2UnitStrc* pUnit)
{
    if (!pUnit)
        return 0;
    return pUnit->tableIndex;
}

__forceinline unsigned int* StateBits(D2StatListStrc* pStats)
{
    return reinterpret_cast<unsigned int*>(reinterpret_cast<unsigned char*>(pStats) + 0xB30);
}

{{__forceinline int CheckState(D2UnitStrc* pUnit, int nState)
{
    if (!pUnit)
        return 0;
    switch (pUnit->dwUnitType)
    {
    default:
        return 0;
    case 0:
    case 1:
    case 3:
        if (nState < GetTables(pUnit->tableIndex)->nStates)
        {
            D2StatListStrc* pStats = pUnit->stats;
            if (!pStats)
                return 0;
            if (pStats->nFlags >= 0)
                return 0;
            return (StateBits(pStats)[unsigned(nState) >> 5] & (1u << (unsigned(nState) & 31))) != 0;
        }
        return 0;
    }
}

||__forceinline int CheckState(D2UnitStrc* pUnit, int nState)
{
    if (!pUnit)
        return 0;
    switch (pUnit->dwUnitType)
    {
    case 0:
    case 1:
    case 3:
        if (nState < GetTables(pUnit->tableIndex)->nStates)
        {
            D2StatListStrc* pStats = pUnit->stats;
            return pStats && pStats->nFlags < 0 && (StateBits(pStats)[unsigned(nState) >> 5] & (1u << (unsigned(nState) & 31))) != 0;
        }
    default:
        return 0;
    }
}

}}inline int IsPlayer(D2UnitStrc* pUnit)
{
    return pUnit && pUnit->dwUnitType == 0;
}

// What a caller keeps to look up the size of a player's shape of its class: nothing when the unit is no player, is dead or is in
// state 186.
struct Lookup_1402D5460
{
    D2UnitStrc** ppUnit;                    // 0x00
    D2GameStrc** ppGame;                    // 0x08

    Triple_140298E50 Get();
};

// 0x00000001402D5460
Triple_140298E50 Lookup_1402D5460::Get()
{
    Triple_140298E50 tResult = {};
    {{D2UnitStrc* pUnit = *ppUnit;||D2UnitStrc*& pUnit = *ppUnit;}}
    {{if (!IsPlayer(pUnit))
        return tResult;
    if (CheckState(pUnit, 186))
        return tResult;
    if (CheckState(pUnit, 7))
        return tResult;
    {||if (IsPlayer(pUnit) && !CheckState(pUnit, 186) && !CheckState(pUnit, 7))
    {||if (pUnit && pUnit->dwUnitType == 0 && !CheckState(pUnit, 186) && !CheckState(pUnit, 7))
    {||if (!IsPlayer(pUnit) || CheckState(pUnit, 186)) return tResult;
    if (!CheckState(pUnit, 7))
    {}}
    {{const int nId = sub_00000001402385C0(pUnit, 0, (*ppGame)->nItemsTxtVersion != 1);
    sub_0000000140298E50((*ppGame)->nItemsTxtVersion, nId, *ppGame, &tResult);||const int nId = sub_00000001402385C0(pUnit, 0, (*ppGame)->nItemsTxtVersion != 1);
    D2GameStrc* pGame = *ppGame;
    sub_0000000140298E50(pGame->nItemsTxtVersion, nId, pGame, &tResult);||const int nId = sub_00000001402385C0(pUnit, 0, (*ppGame)->nItemsTxtVersion != 1);
    sub_0000000140298E50((*ppGame)->nItemsTxtVersion, nId, nullptr, &tResult);}}
    }
    return tResult;
}
