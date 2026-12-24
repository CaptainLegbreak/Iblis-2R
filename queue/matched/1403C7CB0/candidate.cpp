// NPC 148 check: true while quest record 1 state 0 is clear and 0x14033A7B0 says no for the player.
#include "D2Assert.h"

typedef unsigned char uint8_t;

struct D2GameStrc;
struct D2UnitStrc;

struct D2QuestDataStrc
{
    char unk0x00[0x08];
    D2GameStrc* pGame;                      // 0x08
};

struct D2BitBufferStrc
{
    uint8_t* pBuffer;                       // 0x00
};

struct Owner_1402C4E80;
struct Unit_1402C4E80;
void* sub_00000001402C4E80(Owner_1402C4E80* pOwner, Unit_1402C4E80* pUnit);   // 0x00000001402C4E80

int sub_000000014033A7B0(D2UnitStrc* pPlayer, D2GameStrc* pGame, unsigned short nMessage);   // 0x000000014033A7B0

inline int QUESTRECORD_GetQuestState(D2BitBufferStrc* pQuestFlags, int nQuest, int nState)
{
    const int nBit = nQuest * 16 + nState;
    return (pQuestFlags->pBuffer[nBit >> 3] & (1 << (nBit & 7))) != 0;
}

// 0x00000001403C7CB0
bool sub_00000001403C7CB0(D2QuestDataStrc* pQuestData, unsigned short npc, D2UnitStrc* pPlayer)
{
    D2BitBufferStrc* pQuestFlags = (D2BitBufferStrc*)sub_00000001402C4E80((Owner_1402C4E80*)pQuestData->pGame, (Unit_1402C4E80*)pPlayer);
    D2_ASSERT(pQuestFlags);

    const unsigned short nWanted = 148;
    if (!QUESTRECORD_GetQuestState(pQuestFlags, 1, 0) && npc == nWanted && !sub_000000014033A7B0(pPlayer, pQuestData->pGame, nWanted))
        return true;

    return false;
}
