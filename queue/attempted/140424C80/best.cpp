#include "D2Assert.h"

struct D2BitBufferStrc { unsigned char* pBuffer; };
struct D2PlayerDataStrc
{
    char _unk0x00[0x40];
    D2BitBufferStrc* pQuestData[3];         // 0x40
};
struct Unit
{
    int dwUnitType;                         // 0x00
    char _unk0x04[0x0C];
    D2PlayerDataStrc* pPlayerData;          // 0x10
};
struct D2GameStrc
{
    char _unk0x000[0x104];
    unsigned char nDifficulty;              // 0x104
};
struct D2QuestArgStrc
{
    D2GameStrc* pGame;                      // 0x00
    void* _unk0x08;
    Unit* pTarget;                          // 0x10
    Unit* pPlayer;                          // 0x18
};
struct D2Act1Quest4Strc
{
    char _unk0x00[0x84];
    int nItems;                             // 0x84
};
struct D2QuestDataStrc
{
    char _unk0x00[0x20];
    D2Act1Quest4Strc tQuestDataEx;          // 0x20
};
struct D2OptionalBoolStrc
{
    D2OptionalBoolStrc(unsigned char b) : bHasValue(true) { nValue = b; }
    unsigned char nValue;
    bool bHasValue;
};
struct Inventory;

void sub_0000000140366FF0(D2GameStrc* pGame, Unit* pUnit, unsigned int nTag, const D2OptionalBoolStrc& tFlag);   // 0x0000000140366FF0
Inventory* GetPlayerData(Unit* pUnit);   // 0x000000014027D6D0
Unit* ITEMS_FindQuestItemInInventory(Inventory* pInventory, unsigned int nCode, unsigned char nDifficulty);   // 0x000000014032D450

inline D2PlayerDataStrc* UNITS_GetPlayerData(Unit* pUnit)
{
    switch (pUnit ? pUnit->dwUnitType : 6) { case 0: return pUnit->pPlayerData; default: D2_ASSERT(false); } 
}
inline int QUESTRECORD_GetQuestState(D2BitBufferStrc* p, int nQuest, int nState)
{
    D2_ASSERT(p);
    return p->pBuffer[(16 * nQuest + nState) >> 3] & (1 << (nState & 7));
}
inline unsigned char GetDifficulty(D2GameStrc* pGame) { return pGame->nDifficulty; }
inline Unit* FindItem(Unit* pPlayer, unsigned int nCode, unsigned char nDifficulty)
{
    Inventory* pInventory = GetPlayerData(pPlayer);
    return ITEMS_FindQuestItemInInventory(pInventory, nCode, nDifficulty);
}

// ACT1Q4_Callback14_PlayerJoinedGame (Iblis-Codex 0x00592B90, Source/D2Game/Quests/a1q4.cpp).
// 0x0000000140424C80
void sub_0000000140424C80(D2QuestDataStrc* pQuestData, D2QuestArgStrc* pQuestArg)
{
    for (int i = 0; i < 3; ++i)
    {
        if (QUESTRECORD_GetQuestState(UNITS_GetPlayerData(pQuestArg->pPlayer)->pQuestData[i], 4, 0))
        {
            sub_0000000140366FF0(pQuestArg->pGame, pQuestArg->pPlayer, 0x20646B62, (unsigned char)i);
            sub_0000000140366FF0(pQuestArg->pGame, pQuestArg->pPlayer, 0x20736B62, (unsigned char)i);
        }
    }
    D2GameStrc* pGame = pQuestArg->pGame; Unit* pPlayer = pQuestArg->pPlayer; Unit* pScroll = FindItem(pPlayer, 0x20646B62, pGame->nDifficulty);
    pGame = pQuestArg->pGame; pPlayer = pQuestArg->pPlayer; Unit* pDeciphered = FindItem(pPlayer, 0x20736B62, pGame->nDifficulty);
    if (pScroll)
        ++pQuestData->tQuestDataEx.nItems;
    if (pDeciphered)
        ++pQuestData->tQuestDataEx.nItems;
}
