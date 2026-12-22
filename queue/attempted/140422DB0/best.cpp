#include "D2Assert.h"

struct D2GameStrc
{
    char unk0x00[0x104];
    unsigned char nDifficulty;              // 0x104
};
struct QuestBits_140422DB0
{
    char unk0x00[6];
    unsigned char nFlags;                   // 0x06
};
struct QuestEntry_140422DB0
{
    QuestBits_140422DB0* pBits;             // 0x00
};
struct PlayerData_140422DB0
{
    char unk0x00[0x40];
    QuestEntry_140422DB0* pEntries[3];      // 0x40
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    char unk0x04[0x0C];
    PlayerData_140422DB0* pPlayerData;      // 0x10
};
struct D2QuestEventStrc
{
    unsigned char unk0x00;                  // 0x00
    unsigned char unk0x01;                  // 0x01
};
void sub_0000000140366FF0(D2GameStrc* pGame, D2UnitStrc* pUnit, unsigned int dwCode, D2QuestEventStrc* pEvent);   // 0x0000000140366FF0
struct Unit_14027D6D0;
void* sub_000000014027D6D0(Unit_14027D6D0* pUnit);   // 0x000000014027D6D0
struct Unit;
struct Inventory;
Unit* ITEMS_FindQuestItemInInventory(Inventory* pInventory, unsigned code, unsigned char diff);   // 0x000000014032D450

struct QuestContext_140422DB0
{
    D2GameStrc* pGame;                      // 0x00
    char unk0x08[0x10];
    D2UnitStrc* pPlayer;                    // 0x18
};
struct Quest_140422DB0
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
// 0x0000000140422DB0
void sub_0000000140422DB0(Quest_140422DB0* pQuest, QuestContext_140422DB0* pContext)
{
    for (int i = 0; i < 3; ++i)
    {
        D2UnitStrc* pPlayer = pContext->pPlayer;
        D2_ASSERT(pPlayer);
        D2_ASSERT(pPlayer->dwUnitType == 0);
        QuestEntry_140422DB0* pEntry = pPlayer->pPlayerData->pEntries[i];
        D2_ASSERT(pEntry);
        if (pEntry->pBits->nFlags & 1)
        {
            D2QuestEventStrc tEvent;
            tEvent.unk0x01 = 1;
            tEvent.unk0x00 = (unsigned char)i;
            sub_0000000140366FF0(pContext->pGame, pPlayer, ' mdh', &tEvent);
        }
    }
    unsigned char nDifficulty = pContext->pGame->nDifficulty;
    Inventory* pInventory = (Inventory*)sub_000000014027D6D0((Unit_14027D6D0*)pContext->pPlayer);
    if (ITEMS_FindQuestItemInInventory(pInventory, ' mdh', nDifficulty) && pQuest->bActive && pQuest->nStatus != 5)
    {
        ++pQuest->nCount;
        if (pQuest->nCount == 1 && pQuest->bOpen && pQuest->nPhase == 2)
            pQuest->nState = 2;
    }
}
