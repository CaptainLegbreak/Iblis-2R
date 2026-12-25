#include "D2Assert.h"
// Act 3 quest 1 (Lam Esen's Tome), callback 14: a player joined the game. Compare ACT3Q1_Callback14_PlayerJoinedGame
// in Iblis-Codex (1.14d, Source/D2Game/Quests/a3q1.cpp).
struct D2UnitStrc;

struct D2GameStrc
{
    char _unk0x000[0x104];
    unsigned char nSlot;                       // +0x104
};
struct D2BitBufferStrc { unsigned char* pBuffer; };
struct D2PlayerDataStrc
{
    char _unk0x00[0x40];
    D2BitBufferStrc* pQuestFlags[3];                  // +0x40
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
    unsigned char bField25;                       // +0x25
    char _unk0x26[0x2];
    int nTomesInGame;                                // +0x28
};

struct D2OptionalBoolStrc
{
    D2OptionalBoolStrc() : bHasValue(false) {}
    D2OptionalBoolStrc(unsigned char n) { bHasValue = true; bValue = n; }
    unsigned char bValue;
    bool bHasValue;
};
void QUESTS_DeleteItemEx(D2GameStrc* pGame, D2UnitStrc* pUnit, unsigned int nTag, const D2OptionalBoolStrc& tFlag);   // 0x000000014031BC90
// iblis: differs the same address, passed as a reference to the object under the type this unit uses
struct Inventory;
Inventory* sub_0000000140236970(D2UnitStrc* pUnit);   // 0x0000000140236970
// iblis: differs the same object, seen through the types this unit names
D2UnitStrc* ITEMS_FindQuestItem(Inventory* pInventory, unsigned int nCode, unsigned char nSlot);   // 0x00000001402E4180
int VisitPlayer(D2GameStrc* arg1, D2UnitStrc* arg2);   // 0x00000001403EB8F0
D2UnitStrc* SUNIT_IterateUnitsOfType(D2GameStrc* arg1, int arg2, void* arg3, int(*arg4)(D2GameStrc*,D2UnitStrc*,void*));   // 0x000000014032D5F0
const int g_dwBitMasks[32]={0x1u,0x2u,0x4u,0x8u,0x10u,0x20u,0x40u,0x80u,0x100u,0x200u,0x400u,0x800u,0x1000u,0x2000u,0x4000u,0x8000u,0x10000u,0x20000u,0x40000u,0x80000u,0x100000u,0x200000u,0x400000u,0x800000u,0x1000000u,0x2000000u,0x4000000u,0x8000000u,0x10000000u,0x20000000u,0x40000000u,0x80000000u}; // 0x0000000141578EC0
__forceinline int BITMANIP_GetBitState(unsigned char* p, int n) { return p[n >> 3] & g_dwBitMasks[n & 7]; }
__forceinline int QUESTRECORD_GetQuestState(D2BitBufferStrc* p, int quest, int state) { D2_ASSERT(p); int nBase = 16 * quest; return BITMANIP_GetBitState(p->pBuffer, (long long)nBase + state) != 0; }
__forceinline D2PlayerDataStrc* UNITS_GetPlayerData(D2UnitStrc* pUnit)
{
    D2_ASSERT(pUnit);
    D2_ASSERT(pUnit->dwUnitType == 0);
    return pUnit->pPlayerData;
}

// non-original name: any object with a destructor in scope (here an empty one) makes the compiler lay out the cold
// blocks (assert bodies) in the original's order. The original's own object isn't known.
struct ScopeObject
{
    ~ScopeObject() {}
};
struct D2Act3Quest1Strc
{
    char unk0x00[0x5];
    unsigned char bField05;                 // 0x05
    char unk0x06[0x2];
    int nTomesInGame;                       // 0x08
};
// 0x00000001403EC6E0
void sub_00000001403EC6E0(D2QuestDataStrc* pQuestData, D2QuestArgStrc* pQuestArg)
{
    ScopeObject tScope;   // non-original: no code, see ScopeObject
    D2Act3Quest1Strc* pQuestDataEx = reinterpret_cast<D2Act3Quest1Strc*>(reinterpret_cast<char*>(pQuestData) + 0x20);
    for (int i = 0; i < 3; ++i)
    {
        if (QUESTRECORD_GetQuestState(UNITS_GetPlayerData(pQuestArg->pPlayer)->pQuestFlags[i], 17, 0))
            QUESTS_DeleteItemEx(pQuestArg->pGame, pQuestArg->pPlayer, ' bbb', D2OptionalBoolStrc((unsigned char)i));
    }

    const unsigned char nSlot = pQuestArg->pGame->nSlot; auto* pInv = sub_0000000140236970(pQuestArg->pPlayer);
    if (ITEMS_FindQuestItem(pInv, ' bbb', nSlot))
    {
        ++pQuestDataEx->nTomesInGame;
        if (pQuestDataEx->nTomesInGame == 1 && pQuestData->bNotIntro && pQuestDataEx->bField05)
        {
            pQuestDataEx->bField05 = 0;
            pQuestData->nStatusFlags = 0;
            pQuestData->nState = 2;
            SUNIT_IterateUnitsOfType(pQuestData->pGame, 0, nullptr, reinterpret_cast<int (*)(D2GameStrc *,D2UnitStrc *,void *)>(VisitPlayer));
        }
    }
}
