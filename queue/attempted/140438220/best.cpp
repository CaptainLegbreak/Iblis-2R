#include "D2Assert.h"
// Act 3 quest 1 (Lam Esen's Tome), callback 14: a player joined the game. Compare ACT3Q1_Callback14_PlayerJoinedGame
// in Iblis-Codex (1.14d, Source/D2Game/Quests/a3q1.cpp).
struct D2UnitStrc;

struct D2GameStrc
{
    char _unk0x000[0x104];
    unsigned char nDifficulty;                       // +0x104
};
struct D2BitBufferStrc { unsigned char* pBuffer; };
struct D2PlayerDataStrc
{
    char _unk0x00[0x40];
    D2BitBufferStrc* pQuestData[3];                  // +0x40
};
struct D2UnitStrc
{
    int dwUnitType;                                  // +0x00
    char _unk0x04[0xC];
    D2PlayerDataStrc* pPlayerData;                   // +0x10
};
struct D2QuestArgStrc
{
    D2GameStrc* pGame;                               // +0x00
    void* _unk0x08[2];
    D2UnitStrc* pPlayer;                             // +0x18
};
struct D2QuestDataStrc
{
    int nQuestId;                                    // +0x00
    int _unk0x04;
    D2GameStrc* pGame;                               // +0x08
    unsigned char nActNo;                            // +0x10
    unsigned char bNotIntro;                         // +0x11
    unsigned char bActive;                           // +0x12
    unsigned char nState;                            // +0x13
    char _unk0x14[0x8];
    unsigned char nStatusFlags;                      // +0x1C
    char _unk0x1D[0x8];
    unsigned char bTomeActive;                       // +0x25
    char _unk0x26[0x2];
    int nTomesInGame;                                // +0x28
};

struct D2OptionalBoolStrc
{
    D2OptionalBoolStrc() : bHasValue(false) {}
    D2OptionalBoolStrc(unsigned char n) : bValue(n), bHasValue(true) {}
    unsigned char bValue;
    bool bHasValue;
};
void sub_0000000140366FF0(D2GameStrc* pGame, D2UnitStrc* pUnit, unsigned int nTag, const D2OptionalBoolStrc& tFlag);   // 0x0000000140366FF0
struct Inventory;
Inventory* sub_000000014027D6D0(D2UnitStrc* pUnit);   // 0x000000014027D6D0
D2UnitStrc* ITEMS_FindQuestItemInInventory(Inventory* pInventory, unsigned int nCode, unsigned char nDifficulty);   // 0x000000014032D450
void VisitPlayer();   // 0x0000000140437580
void SUNIT_IterateUnitsOfType(D2GameStrc* pGame, int nUnitType, void* pArg, void (*pfCallback)());   // 0x0000000140378CE0
const int g_dwBitMasks[32]={0x1u,0x2u,0x4u,0x8u,0x10u,0x20u,0x40u,0x80u,0x100u,0x200u,0x400u,0x800u,0x1000u,0x2000u,0x4000u,0x8000u,0x10000u,0x20000u,0x40000u,0x80000u,0x100000u,0x200000u,0x400000u,0x800000u,0x1000000u,0x2000000u,0x4000000u,0x8000000u,0x10000000u,0x20000000u,0x40000000u,0x80000000u}; // 0x000000014165ABB0
__forceinline int BITMANIP_GetBitState(unsigned char* p, int n) { return p[n >> 3] & g_dwBitMasks[n & 7]; }
__forceinline int QUESTRECORD_GetQuestState(D2BitBufferStrc* p, int quest, int state) { D2_ASSERT(p); int nBase = 16 * quest; return BITMANIP_GetBitState(p->pBuffer, (long long)nBase + state) != 0; }
__forceinline D2PlayerDataStrc* UNITS_GetPlayerData(D2UnitStrc* pUnit)
{
    D2_ASSERT(pUnit);
    D2_ASSERT(pUnit->dwUnitType == 0);
    return pUnit->pPlayerData;
}

// 0x0000000140438220
void sub_0000000140438220(D2QuestDataStrc* pQuestData, D2QuestArgStrc* pQuestArg)
{
    for (int i = 0; i < 3; ++i)
    {
        if (QUESTRECORD_GetQuestState(UNITS_GetPlayerData(pQuestArg->pPlayer)->pQuestData[i], 17, 0))
            sub_0000000140366FF0(pQuestArg->pGame, pQuestArg->pPlayer, ' bbb', D2OptionalBoolStrc((unsigned char)i));
    }

    if (ITEMS_FindQuestItemInInventory(sub_000000014027D6D0(pQuestArg->pPlayer), ' bbb', pQuestArg->pGame->nDifficulty))
    {
        ++pQuestData->nTomesInGame;
        if (pQuestData->nTomesInGame == 1 && pQuestData->bNotIntro && pQuestData->bTomeActive)
        {
            pQuestData->bTomeActive = 0;
            pQuestData->nStatusFlags = 0;
            pQuestData->nState = 2;
            SUNIT_IterateUnitsOfType(pQuestData->pGame, 0, nullptr, VisitPlayer);
        }
    }
}
