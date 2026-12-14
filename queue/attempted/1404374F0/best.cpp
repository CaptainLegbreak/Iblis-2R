#include "D2Assert.h"

struct Unit;
struct Game
{
    unsigned char reserved[260];
    unsigned char difficulty;               // 0x104
};
struct Quest_1404374F0
{
    void* callbacks;                        // 0x00
    Game* game;                             // 0x08
    unsigned char reserved[4];              // 0x10
    unsigned char bActive;                  // 0x14
};
struct QuestFlags_1404374F0
{
    unsigned char reserved[0x20];
    unsigned int nFlags;                    // 0x20
};

void* GetPlayerData(Unit* pUnit);   // 0x000000014027D6D0
void* sub_000000014032D450(void* pPlayerData, int nCode, int nDifficulty);   // 0x000000014032D450

// Quest status check for event 254: true unless the player has no matching entry for the game's difficulty
// (skipped when the quest is active and neither flag is set).
// 0x00000001404374F0
bool sub_00000001404374F0(Quest_1404374F0* pQuest, unsigned short nEvent, Unit* pPlayer, QuestFlags_1404374F0** ppFlags)
{
    if (nEvent == 254)
    {
        if (pQuest->bActive == 1)
        {
            D2_ASSERT(ppFlags);
            QuestFlags_1404374F0* pFlags = *ppFlags;
            if (!(pFlags->nFlags & 0x10000) && !(pFlags->nFlags & 0x80000000))
                return true;
        }
        int nDifficulty = pQuest->game->difficulty;
        if (sub_000000014032D450(GetPlayerData(pPlayer), 0x20626262, nDifficulty))
            return true;
    }
    return false;
}
