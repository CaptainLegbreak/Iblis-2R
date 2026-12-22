// NPC 148 check: true while quest record 1 state 0 is clear and 0x140386030 says no for the player.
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

struct Owner_14030DF30;
struct Unit_14030DF30;
void* sub_000000014030DF30(Owner_14030DF30* pOwner, Unit_14030DF30* pUnit);   // 0x000000014030DF30

int sub_0000000140386030(D2UnitStrc* pPlayer, D2GameStrc* pGame, unsigned short nMessage);   // 0x0000000140386030

inline int QUESTRECORD_GetQuestState(D2BitBufferStrc* pQuestFlags, int nQuest, int nState)
{
    const int nBit = nQuest * 16 + nState;
    return (pQuestFlags->pBuffer[nBit >> 3] & (1 << (nBit & 7))) != 0;
}

// 0x0000000140420280
bool sub_0000000140420280(D2QuestDataStrc* pQuestData, unsigned short npc, D2UnitStrc* pPlayer)
{
    D2BitBufferStrc* pQuestFlags = (D2BitBufferStrc*)sub_000000014030DF30((Owner_14030DF30*)pQuestData->pGame, (Unit_14030DF30*)pPlayer);
    D2_ASSERT(pQuestFlags);

    const unsigned short nWanted = 148;
    if (!QUESTRECORD_GetQuestState(pQuestFlags, 1, 0) && npc == nWanted && !sub_0000000140386030(pPlayer, pQuestData->pGame, nWanted))
        return true;

    return false;
}
