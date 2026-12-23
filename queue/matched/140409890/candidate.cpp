// iblis: std:c++17
// Two quest-record checks for quest 9 on one player, each an inlined callback (LTCG): with state 5 set, count the
// player toward quest 8 unless they hold an "ass " item (as in 0x14040A580); with state 13 set, play sound 0x39.
#include "D2Assert.h"

typedef unsigned char uint8_t;
typedef unsigned short uint16_t;
typedef unsigned int uint32_t;

struct Unit
{
    int type;                               // 0x00
    int classId;                            // 0x04
    char unk0x08[0xB2 - 0x08];
    uint16_t nSoundId;                      // 0xB2
    char unk0xB4[0xB8 - 0xB4];
    Unit* pSoundSync;                       // 0xB8
    char unk0xC0[0x124 - 0xC0];
    uint32_t flags;                      // 0x124
};
struct Quest_140409890
{
    int id;                                 // 0x00
    unsigned char reserved[48];
    int count;                              // 0x34
    unsigned char padding[728];
    Quest_140409890* next;                            // 0x310
};
struct QuestList
{
    Quest_140409890* first;                           // 0x00
};
struct Game
{
    unsigned char reserved[260];
    unsigned char difficulty;               // 0x104
    unsigned char padding[8403];
    QuestList* quests;                      // 0x21D8
};
struct D2BitBufferStrc
{
    uint8_t* pBuffer;                       // 0x00
};

struct Owner_14030DF30;
struct Unit_14030DF30;
void* sub_000000014030DF30(Owner_14030DF30* pOwner, Unit_14030DF30* pUnit);   // 0x000000014030DF30
void sub_00000001402AA2B0(Unit* pUnit);   // 0x00000001402AA2B0
void* GetPlayerData(Unit*); // 0x14027D6D0
struct Inventory;
Unit*ITEMS_FindQuestItemInInventory(Inventory*pInventory,unsigned code,unsigned char diff);   // 0x000000014032D450

inline D2BitBufferStrc* QuestFlags(Game* pGame, Unit* pPlayer)
{
    return (D2BitBufferStrc*)sub_000000014030DF30((Owner_14030DF30*)pGame, (Unit_14030DF30*)pPlayer);
}

inline int QuestRecord_GetBit(D2BitBufferStrc* pQuestFlags, int nQuest, int nState)
{

    return (pQuestFlags->pBuffer[(nQuest * 16 + nState) >> 3] >> ((nQuest * 16 + nState) & 7)) & 1;
}

inline void SUNIT_AttachSound(Unit* pUnit, int nSound, Unit* pSoundUnit)
{
    D2_ASSERT(pUnit);
    pUnit->pSoundSync = pSoundUnit;
    pUnit->nSoundId = nSound;
    sub_00000001402AA2B0(pUnit);
    pUnit->flags |= 0x400;
}

inline void CountPlayerWithoutBook(Game* game, Unit* player)
{
    D2BitBufferStrc* pQuestFlags = QuestFlags(game, player);
    D2_ASSERT(pQuestFlags);
    if (!QuestRecord_GetBit(pQuestFlags, 9, 5))
        return;

    Quest_140409890* quest = game->quests ? game->quests->first : nullptr;
    while (quest && quest->id != 8)
        quest = quest->next;
    if (quest)
    {
        if (!((void*)ITEMS_FindQuestItemInInventory((Inventory*)(GetPlayerData(player)), 544437089, game->difficulty)))
            ++quest->count;
    }
}

inline void PlayQuestSound(Game* game, Unit* player)
{
    D2BitBufferStrc* pQuestFlags = QuestFlags(game, player);
    D2_ASSERT(pQuestFlags);
    if (QuestRecord_GetBit(pQuestFlags, 9, 13))
        SUNIT_AttachSound(player, 0x39, player);
}

// 0x0000000140409890
int sub_0000000140409890(Game* game, Unit* player)
{
    CountPlayerWithoutBook(game, player);
    PlayQuestSound(game, player);
    return 0;
}
