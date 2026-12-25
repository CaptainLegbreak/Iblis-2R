#include "D2Assert.h"

struct D2GameStrc
{
    char unk0x00[0x104];
    unsigned char nSlot;              // 0x104
};
struct QuestBits_1403CAAD0
{
    char unk0x00[6];
    unsigned char nFlags;                   // 0x06
};
struct QuestEntry_1403CAAD0
{
    QuestBits_1403CAAD0* pBits;             // 0x00
};
struct PlayerData_1403CAAD0
{
    char unk0x00[0x40];
    QuestEntry_1403CAAD0* pEntries[3];      // 0x40
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    char unk0x04[0x0C];
    PlayerData_1403CAAD0* pPlayerData;      // 0x10
};
struct D2QuestEventStrc
{
    unsigned char unk0x00;                  // 0x00
    unsigned char unk0x01;                  // 0x01
};
void QUESTS_DeleteItemEx(D2GameStrc* pGame, D2UnitStrc* pUnit, unsigned int dwCode, D2QuestEventStrc* pEvent);   // 0x000000014031BC90
// iblis: differs the same object, seen through the types this unit names
struct Unit_140236970;
void* sub_0000000140236970(Unit_140236970* pUnit);   // 0x0000000140236970
struct Unit;
struct Inventory;
Unit* ITEMS_FindQuestItem(Inventory* pInventory, unsigned code, unsigned char diff);   // 0x00000001402E4180

struct QuestContext_1403CAAD0
{
    D2GameStrc* pGame;                      // 0x00
    char unk0x08[0x10];
    D2UnitStrc* pPlayer;                    // 0x18
};
struct Quest_1403CAAD0
{
    char unk0x00[0x11];
    bool bActive;                           // 0x11
    char unk0x12;
    unsigned char nState;                   // 0x13
    unsigned char nStatus;                  // 0x14
    char unk0x15[0x21 - 0x15];
    bool bOpen;                             // 0x21
    char unk0x22[0xB8 - 0x22];
    int nPhase;                             // 0xB8
    int nCount;                             // 0xBC
};

// For each of the three quest slots whose first flag is set, sends the player the ' mdh' event; then, if the
// player carries the ' mdh' item, counts it and moves the quest on the first time.
// non-original name: any object with a destructor in scope (here an empty one) makes the compiler lay out the cold
// blocks (assert bodies) in the original's order. The original's own object isn't known.
struct ScopeObject
{
    ~ScopeObject() {}
};
// 0x00000001403CAAD0
void sub_00000001403CAAD0(Quest_1403CAAD0* pQuest, QuestContext_1403CAAD0* pContext)
{
    ScopeObject tScope;   // non-original: no code, see ScopeObject
    for (int i = 0; i < 3; ++i)
    {
        D2UnitStrc* pPlayer = pContext->pPlayer;
        D2_ASSERT(pPlayer);
        D2_ASSERT(pPlayer->dwUnitType == 0);
        QuestEntry_1403CAAD0* pEntry = pPlayer->pPlayerData->pEntries[i];
        D2_ASSERT(pEntry);
        if (pEntry->pBits->nFlags & 1)
        {
            D2QuestEventStrc tEvent;
            tEvent.unk0x01 = 1;
            tEvent.unk0x00 = (unsigned char)i;
            QUESTS_DeleteItemEx(pContext->pGame, pPlayer, ' mdh', &tEvent);
        }
    }
    unsigned char nSlot = pContext->pGame->nSlot;
    Inventory* pInventory = (Inventory*)sub_0000000140236970((Unit_140236970*)pContext->pPlayer);
    if (ITEMS_FindQuestItem(pInventory, ' mdh', nSlot) && pQuest->bActive && pQuest->nStatus != 5)
    {
        ++pQuest->nCount;
        if (pQuest->nCount == 1 && pQuest->bOpen && pQuest->nPhase == 2)
            pQuest->nState = 2;
    }
}
