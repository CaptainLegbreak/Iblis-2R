// 0x00000001405077C0  Source/D2Game/Unit/PlayerList.cpp
// Adapted from Iblis-Codex's PLAYERLIST_AllocPlayerList (1.14d, Source/D2Game/Unit/PlayerList.cpp).

#include "D2Assert.h"

typedef unsigned long long size_t;

struct D2UnitStrc;
struct D2GameStrc;

struct D2PlayerListStrc
{
    int nUnitGUID;                                   // +0x00
    char _unk0x04[0x4];
    long long field_8;                               // +0x08
    int field_10;                                    // +0x10
    char _unk0x14[0x4];
    D2PlayerListStrc* pNext;                         // +0x18
};

struct D2PlayerDataStrc
{
    char _unk0x00[0x88];
    D2PlayerListStrc* pPlayerList;                   // +0x88
};

struct D2AllocatorStrc;

struct D2AllocatorVTableStrc
{
    void (*pfReserved0)();
    void* (*pfAlloc)(D2AllocatorStrc* pAllocator, size_t nSize, size_t nAlign);   // +0x08
};

struct D2AllocatorStrc
{
    const D2AllocatorVTableStrc* pVTable;
};

D2PlayerDataStrc* UNITS_GetPlayerData(D2UnitStrc* pUnit);   // 0x000000014034B240
int STATES_CheckState(D2UnitStrc* pUnit, int nState);   // 0x00000001403351B0
D2PlayerListStrc* PLAYERLIST_FindPlayerList(D2UnitStrc* pPlayer1, D2UnitStrc* pPlayer2);   // 0x00000001405080A0
void sub_0000000140A20BB0();   // 0x0000000140A20BB0
D2AllocatorStrc* sub_0000000140A20C80();   // 0x0000000140A20C80
int UNITS_GetUnitId(D2UnitStrc* pUnit, const char* szFile, int nLine);   // 0x000000014034A330
short SUNIT_GetPartyId(D2UnitStrc* pPlayer);   // 0x000000014048E480

// 0x00000001405077C0
void PLAYERLIST_AllocPlayerList(D2GameStrc* pGame, D2UnitStrc* pPlayer1, D2UnitStrc* pPlayer2)
{
    D2PlayerDataStrc* pPlayerData = UNITS_GetPlayerData(pPlayer1);
    if (pPlayer1 == pPlayer2 || STATES_CheckState(pPlayer2, 7) || STATES_CheckState(pPlayer1, 7) || STATES_CheckState(pPlayer2, 186) || STATES_CheckState(pPlayer1, 186))
    {
        return;
    }

    if (PLAYERLIST_FindPlayerList(pPlayer1, pPlayer2))
    {
        return;
    }

    sub_0000000140A20BB0();
    D2AllocatorStrc* pAllocator = sub_0000000140A20C80();
    const auto pfAlloc = pAllocator->pVTable->pfAlloc;
    D2PlayerListStrc* pPlayerList = (D2PlayerListStrc*)pfAlloc(pAllocator, sizeof(D2PlayerListStrc), 16);
    *pPlayerList = {};

#line 121 "D2Game\\src\\Unit\\PlayerList.cpp"
    pPlayerList->nUnitGUID = UNITS_GetUnitId(pPlayer2, __FILE__, __LINE__);
    pPlayerList->field_8 = 0;
    pPlayerList->field_10 = (unsigned short)SUNIT_GetPartyId(pPlayer2) != 0xFFFF;
    pPlayerList->pNext = pPlayerData->pPlayerList;
    pPlayerData->pPlayerList = pPlayerList;
}
