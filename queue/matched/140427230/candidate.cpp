// argument 6 of DropItem (counting this, where there is one): never read, so the link dropped it, and what the original passed isn't known; the 0 stands for it
// Quest 4 NPC event: a player without state 10 who has finished quest 26 (expansion record) or quest 40 gets
// state 10; then every player is told, and the target drops eight items with the 'vps ' drop code.
#include "D2Assert.h"

typedef unsigned char uint8_t;

struct D2BitBufferStrc
{
    uint8_t* pBuffer;                       // 0x00
};

struct D2GameStrc
{
    char unk0x00[0x106];
    uint8_t nItemsTxtVersion;               // 0x106
};

struct D2UnitStrc
{
    char unk0x00[0x118];
    int dwDropItemCode;                     // 0x118
};

struct D2QuestDataStrc;

struct D2QuestArgStrc
{
    D2GameStrc* pGame;                      // 0x00
    char unk0x08[0x10 - 0x08];
    D2UnitStrc* pTarget;                    // 0x10
    D2UnitStrc* pPlayer;                    // 0x18
};

typedef int(*SUNIT_IterateCallback)(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pData);

D2BitBufferStrc* sub_000000014030DF30(D2GameStrc* pGame, D2UnitStrc* pPlayer);   // 0x000000014030DF30
// iblis: differs the entry it returns is the player's quest flag buffer, read here through its buffer pointer
void SUNIT_IterateUnitsOfType(D2GameStrc* pGame, int nUnitType, D2UnitStrc* pUnit, SUNIT_IterateCallback pfCallback);   // 0x0000000140378CE0
// iblis: differs typed with the quest tree's unit and callback types; the iterator passes each unit and the data pointer to the callback
int sub_00000001404271B0(D2GameStrc* pGame, D2UnitStrc* pPlayer, void* pData);   // 0x00000001404271B0
// iblis: differs declared with the unit iterator's callback type
void DropItem(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pPlayer, int* pItemLevel, int nUnused, int nQuality, int nFlags);   // 0x000000014032CE10

static const int gnMasks[8] = { 1, 2, 4, 8, 16, 32, 64, 128 };

inline int QUESTRECORD_GetQuestState(D2BitBufferStrc* pQuestFlags, int nQuest, int nState)
{
    D2_ASSERT(pQuestFlags);
    const int nBit = nQuest * 16 + nState;
    return (pQuestFlags->pBuffer[nBit >> 3] & gnMasks[nBit & 7]) != 0;
}

inline void QUESTRECORD_SetQuestState(D2BitBufferStrc* pQuestFlags, int nQuest, int nState)
{
    D2_ASSERT(pQuestFlags);
    const int nBit = nQuest * 16 + nState;
    pQuestFlags->pBuffer[nBit >> 3] |= gnMasks[nBit & 7];
}

// 0x0000000140427230
void sub_0000000140427230(D2QuestDataStrc* pQuestData, D2QuestArgStrc* pQuestArg)
{
    if (pQuestArg->pPlayer)
    {
        if (QUESTRECORD_GetQuestState(sub_000000014030DF30(pQuestArg->pGame, pQuestArg->pPlayer), 4, 10))
            return;

        if (pQuestArg->pGame->nItemsTxtVersion != 1)
        {
            if (!QUESTRECORD_GetQuestState(sub_000000014030DF30(pQuestArg->pGame, pQuestArg->pPlayer), 40, 0))
                return;
        }
        else
        {
            if (!QUESTRECORD_GetQuestState(sub_000000014030DF30(pQuestArg->pGame, pQuestArg->pPlayer), 26, 0))
                return;
        }

        QUESTRECORD_SetQuestState(sub_000000014030DF30(pQuestArg->pGame, pQuestArg->pPlayer), 4, 10);
    }

    SUNIT_IterateUnitsOfType(pQuestArg->pGame, 0, pQuestArg->pTarget, sub_00000001404271B0);

    D2_ASSERT(pQuestArg->pTarget);
    pQuestArg->pTarget->dwDropItemCode = ' spv';
    for (int i = 0; i < 8; ++i)
    {
        int nItemLevel;
        DropItem(pQuestArg->pGame, pQuestArg->pTarget, nullptr, &nItemLevel, 0, 0, 0);
    }
}
