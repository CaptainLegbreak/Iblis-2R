// 0x00000001403470B0  D2Common\src\Units\Units.cpp
// D2R-only: adds an entry to a player's list at pPlayerData + 0x220 unless one with the same key is
// already there. Written from the disassembly; the brief's Codex pairing
// (UNITS_SetTargetUnitForPlayerOrMonster) is a different function.
#include "D2Assert.h"

struct D2PlayerEntryListStrc;
struct D2PlayerDataStrc
{
    unsigned char unk0x00[0x220];
    unsigned char tEntries[1];
};
struct D2UnitStrc
{
    int dwUnitType;
    unsigned char unk0x04[0xC];
    D2PlayerDataStrc* pPlayerData;
};
struct D2PlayerEntryStrc
{
    int nId;
    unsigned char nType;
    unsigned short wParam;
    int nValue;
};

void* sub_00000001403D87D0(D2PlayerEntryListStrc* pList, unsigned char nType, int nId);   // 0x00000001403D87D0
void sub_00000001403D8060(D2PlayerEntryListStrc* pList, unsigned char nType, int nId, unsigned short wParam, int nValue);   // 0x00000001403D8060

inline D2PlayerEntryListStrc* UNITS_GetPlayerEntryList(D2UnitStrc* pUnit)
{
    D2PlayerDataStrc* pPlayerData = pUnit->pPlayerData;
#line 2278 "D2Common\\src\\Units\\Units.cpp"
    D2_ASSERT(pPlayerData);
    return !pPlayerData ? nullptr : (D2PlayerEntryListStrc*)pPlayerData->tEntries;
}

inline bool UNITS_AddPlayerEntry(D2UnitStrc* pUnit, unsigned char nType, int nId, unsigned short wParam, int nValue)
{
    D2PlayerEntryListStrc* pList = UNITS_GetPlayerEntryList(pUnit);
    if (!pList)
    {
#line 2303 "D2Common\\src\\Units\\Units.cpp"
        D2_ASSERT(pList);
        return false;
    }

    if (sub_00000001403D87D0(pList, nType, nId))
    {
        return false;
    }

    sub_00000001403D8060(pList, nType, nId, wParam, nValue);
    return true;
}

// 0x00000001403470B0
bool sub_00000001403470B0_AddPlayerEntry(D2UnitStrc* pUnit, const D2PlayerEntryStrc* pEntry)
{
    const int nValue = pEntry->nValue;
    const unsigned short wParam = pEntry->wParam;
    const int nId = pEntry->nId;
    const unsigned char nType = pEntry->nType;

#line 2296 "D2Common\\src\\Units\\Units.cpp"
    D2_ASSERT(pUnit->dwUnitType == 0);
    if (pUnit->dwUnitType != 0)
    {
        return false;
    }

    return UNITS_AddPlayerEntry(pUnit, nType, nId, wParam, nValue);
}
