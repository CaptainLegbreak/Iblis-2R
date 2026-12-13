// Quest record 14: while states 0 and 1 are clear, when the player is within 30 of quest 11's stored position,
// mark quest 11 triggered, remember the player's unit id (-1 with no player) and return 1.
#include "D2Assert.h"

typedef unsigned char uint8_t;

struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    int dwClassId;                          // 0x04
    int id;                                 // 0x08
};
struct D2QuestDataStrc
{
    int id;                                 // 0x00
    char unk0x04[0x3E - 0x04];
    uint8_t bTriggered;                     // 0x3E
    char unk0x3F[0x40 - 0x3F];
    int objectGuid40;                        // 0x40
    int nX;                                 // 0x44
    int nY;                                 // 0x48
    char unk0x4C[0x310 - 0x4C];
    D2QuestDataStrc* next;                  // 0x310
};
struct QuestList
{
    D2QuestDataStrc* first;                 // 0x00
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
unsigned int sub_0000000140413400(D2UnitStrc* pUnit, int nX, int nY);   // 0x0000000140413400

inline int QUESTRECORD_GetQuestState(D2BitBufferStrc* pQuestFlags, int nQuest, int nState)
{
    const int nBit = nQuest * 16 + nState;
    return (pQuestFlags->pBuffer[nBit >> 3] & (1 << (nBit & 7))) != 0;
}

inline int UNITS_GetUnitId(D2UnitStrc* pUnit)
{
    return !pUnit ? -1 : pUnit->id;
}

inline D2QuestDataStrc* QUESTS_GetQuestData(Game* pGame, int nQuestId)
{
    if (pGame->quests)
    {
        for (D2QuestDataStrc* pQuest = pGame->quests->first; pQuest; pQuest = pQuest->next)
        {
            if (pQuest->id == nQuestId)
                return pQuest;
        }
    }
    return nullptr;
}

// 0x000000014040EEA0
int sub_000000014040EEA0(Game* game, D2UnitStrc* player)
{
    D2BitBufferStrc* pQuestFlags = (D2BitBufferStrc*)sub_000000014030DF30((Owner_14030DF30*)game, (Unit_14030DF30*)player);
    D2_ASSERT(pQuestFlags);

    if (QUESTRECORD_GetQuestState(pQuestFlags, 14, 0) || QUESTRECORD_GetQuestState(pQuestFlags, 14, 1))
        return 0;

    D2QuestDataStrc* quest = QUESTS_GetQuestData(game, 11);

    if (sub_0000000140413400(player, quest->nX, quest->nY) > 30)
        return 0;

    quest->bTriggered = 1;
    quest->objectGuid40 = UNITS_GetUnitId(player);
    return 1;
}
