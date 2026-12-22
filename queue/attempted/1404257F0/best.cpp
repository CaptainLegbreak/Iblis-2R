// Tells whether a player may use a quest object. Object 0x94: yes with the quest item 'bks' while the quest is at
// step 4 and unfinished, at step 1 unless flag 1 is set, at step 6 with flag 0x2000 and without flag 1, else with
// flag 2. Object 0x109: yes when the player is on the first list, no when on the second, else by flag 0x2000.

#include "D2Assert.h"

struct Unit_14027D6D0;
void* sub_000000014027D6D0(Unit_14027D6D0* pUnit);   // 0x000000014027D6D0
struct Inventory;
struct Unit;
Unit* ITEMS_FindQuestItemInInventory(Inventory* pInventory, unsigned code, unsigned char diff);   // 0x000000014032D450

struct QuestRecord_1404257F0
{
    char unk0x00[0x08];
    unsigned char nFlags08;                 // 0x08
    unsigned char nFlags09;                 // 0x09
};

struct QuestRef_1404257F0
{
    QuestRecord_1404257F0* pRecord;         // 0x00
};

struct Game_1404257F0
{
    char unk0x000[0x104];
    unsigned char nDifficulty;              // 0x104
};

struct Player_1404257F0
{
    char unk0x00[0x08];
    unsigned int id;                        // 0x08
    char unk0x0C[0xD8 - 0x0C];
    Game_1404257F0* pGame;                  // 0xD8
};

struct QuestState_1404257F0
{
    char unk0x000[0x14];
    unsigned char nStep;                    // 0x014
    char unk0x015[0xE0 - 0x15];
    unsigned int aFirst[0x20];              // 0x0E0
    unsigned short nFirstCount;             // 0x160
    char unk0x162[2];
    unsigned int aSecond[0x20];             // 0x164
    unsigned short nSecondCount;            // 0x1E4
};

// 0x00000001404257F0
bool sub_00000001404257F0(QuestState_1404257F0* pQuest, short nObject, Player_1404257F0* pPlayer, QuestRef_1404257F0* pRef)
{
    D2_ASSERT(pRef);

    const int bFlag1 = pRef->pRecord->nFlags08 & 1;
    const int bFlag2000 = pRef->pRecord->nFlags09 & 0x20;
    const int bFlag2 = pRef->pRecord->nFlags08 & 2;

    if (nObject == 0x94)
    {
        if (pQuest->nStep == 4 && !bFlag1 && !bFlag2)
        {
            D2_ASSERT(pPlayer);
            const unsigned char nDifficulty = pPlayer->pGame->nDifficulty;
            Inventory* pInventory = (Inventory*)sub_000000014027D6D0((Unit_14027D6D0*)pPlayer);
            if (ITEMS_FindQuestItemInInventory(pInventory, ' skb', nDifficulty))
                return true;
        }
        if (pQuest->nStep == 1)
        {
            if (!bFlag1)
                return true;
        }
        else if (pQuest->nStep == 6 && bFlag2000 && !bFlag1)
            return true;
        return bFlag2 != 0;
    }
    if (nObject == 0x109)
    {
        const unsigned int nId = pPlayer ? pPlayer->id : -1;
        for (int i = 0; i < pQuest->nFirstCount; ++i)
        {
            if (pQuest->aFirst[i] == nId)
                return true;
        }
        const unsigned int nId2 = pPlayer ? pPlayer->id : -1;
        for (int i = 0; i < pQuest->nSecondCount; ++i)
        {
            if (pQuest->aSecond[i] == nId2)
                return false;
        }
        return bFlag2000 != 0;
    }
    return false;
}
