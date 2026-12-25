#include "D2Assert.h"

struct D2BitBufferStrc { unsigned char* pBuffer; };
struct D2PlayerDataStrc
{
    char _unk0x00[0x40];
    D2BitBufferStrc* pQuestFlags[3];         // 0x40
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
    unsigned char nSlot;              // 0x104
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
    int nScrollsInGame;                             // 0x84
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

void QUESTS_DeleteItemEx(D2GameStrc* pGame, Unit* pUnit, unsigned int nTag, const D2OptionalBoolStrc& tFlag);   // 0x000000014031BC90
// iblis: differs the same address, passed as a reference to the object under the type this unit uses
Inventory* GetPlayerData(Unit* pUnit);   // 0x0000000140236970
// iblis: differs the same object, seen through the types this unit names
Unit* ITEMS_FindQuestItem(Inventory* pInventory, unsigned int nCode, unsigned char nSlot);   // 0x00000001402E4180

inline D2BitBufferStrc* UNITS_GetQuestFlags(Unit* pPlayer, int nSlot)
{
    D2_ASSERT(pPlayer != nullptr && true);
    switch (pPlayer->dwUnitType) { case 0: return pPlayer->pPlayerData->pQuestFlags[nSlot]; default: D2_ASSERT(false); }
}
inline int QUESTRECORD_GetQuestState(D2BitBufferStrc* p, int nQuest, int nState)
{
    D2_ASSERT(p);
    return p->pBuffer[(16 * nQuest + nState) >> 3] & (1 << (nState & 7));
}
inline unsigned char GetDifficulty(D2GameStrc* pGame) { return pGame->nSlot; }
inline Unit* FindItem(Unit* pPlayer, unsigned int nCode, unsigned char nSlot)
{
    Inventory* pInventory = GetPlayerData(pPlayer);
    return ITEMS_FindQuestItem(pInventory, nCode, nSlot);
}

// ACT1Q4_Callback14_PlayerJoinedGame (Iblis-Codex 0x00592B90, Source/D2Game/Quests/a1q4.cpp).
// non-original name: any object with a destructor in scope (here an empty one) makes the compiler lay out the cold
// blocks (assert bodies) in the original's order. The original's own object isn't known.
struct ScopeObject
{
    ~ScopeObject() {}
};
// 0x00000001403CCA70
void sub_00000001403CCA70(D2QuestDataStrc* pQuestFlags, D2QuestArgStrc* pQuestArg)
{
    ScopeObject tScope;   // non-original: no code, see ScopeObject
    for (int i = 0; i < 3; ++i)
    {
        if (QUESTRECORD_GetQuestState(UNITS_GetQuestFlags(pQuestArg->pPlayer, i), 4, 0))
        {
            QUESTS_DeleteItemEx(pQuestArg->pGame, pQuestArg->pPlayer, 0x20646B62, (unsigned char)i);
            QUESTS_DeleteItemEx(pQuestArg->pGame, pQuestArg->pPlayer, 0x20736B62, (unsigned char)i);
        }
    }
    D2GameStrc* pGame = pQuestArg->pGame; Unit* pPlayer = pQuestArg->pPlayer; Unit* pScroll = FindItem(pPlayer, 0x20646B62, pGame->nSlot);
    pGame = pQuestArg->pGame; pPlayer = pQuestArg->pPlayer; Unit* pDeciphered = FindItem(pPlayer, 0x20736B62, pGame->nSlot);
    if (pScroll)
        ++pQuestFlags->tQuestDataEx.nScrollsInGame;
    if (pDeciphered)
        ++pQuestFlags->tQuestDataEx.nScrollsInGame;
}
