// 0x00000001403A3B00  attaches a player's client record to the player unit: copies its ids, links both ways, names
// the unit, then refreshes the unit

#include "D2Assert.h"

struct D2UnitStrc;
struct PlayerData_1403A3B00
{
    unsigned char pad00[0xF0];
    struct Client_1403A3B00* pClient;   // 0xF0
};

struct Unit
{
    int type;                          // 0x00  0 = player
    int n04;
    int id;                            // 0x08
    int n0C;
    PlayerData_1403A3B00* pPlayerData;  // 0x10
};

struct Client_1403A3B00
{
    unsigned char pad00[0x2C];
    char szName[0x270];                 // 0x2C
    int nUnitType;                      // 0x29C
    int nUnitId;                        // 0x2A0
    unsigned char pad2A4[0x4];
    Unit* pUnit;                        // 0x2A8
};

struct Game_1403A3B00
{
    unsigned char pad00[0x1A8];
    unsigned char tList[1];             // 0x1A8
};

void sub_00000001402819F0(Unit* unit, const char* name);   // 0x00000001402819F0
void sub_0000000140376600(D2UnitStrc* pUnit, void* pList);   // 0x0000000140376600
void UNITS_ChangeAnimMode(D2UnitStrc* pUnit, int nMode);   // 0x000000014027F320

// 0x00000001403A3B00
void sub_00000001403A3B00(Game_1403A3B00* pGame, Unit* pUnit, Client_1403A3B00* pClient)
{
    D2_ASSERT(pClient);
    if (pUnit)
    {
        pClient->nUnitType = pUnit->type;
        pClient->nUnitId = pUnit->id;
        pClient->pUnit = pUnit;
    }
    else
    {
        pClient->pUnit = nullptr;
    }
    D2_ASSERT(pUnit);
    D2_ASSERT(pUnit->type == 0);
    pUnit->pPlayerData->pClient = pClient;
    sub_00000001402819F0(pUnit, pClient->szName);
    sub_0000000140376600((D2UnitStrc*)pUnit, pGame->tList);
    UNITS_ChangeAnimMode((D2UnitStrc*)pUnit, 1);
}
