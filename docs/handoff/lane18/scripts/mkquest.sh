#!/bin/bash
# usage: mkquest.sh VA16 QUEST ID SETBYTEHEX  (states 0, 1, 13 checked; sets bit 14)
VA=$1; Q=$2; ID=$3; B=$4
cat <<CPP
#include "D2Assert.h"
struct D2GameStrc;
struct D2UnitStrc;
struct D2BitBufferStrc
{
    unsigned char* pBuffer;
};
struct Owner_14030DF30;
struct Unit_14030DF30;
void* sub_000000014030DF30(Owner_14030DF30* pOwner, Unit_14030DF30* pUnit);   // 0x000000014030DF30
void sub_000000014036BB80(D2UnitStrc* pPlayer, int nQuestId);   // 0x000000014036BB80

// QUESTRECORD_GetQuestState, inlined across files by LTCG.
inline int QuestRecord_GetBit(D2BitBufferStrc* pQuestFlags, int nQuest, int nState)
{
    int nBit = nQuest * 16 + nState;
    return (pQuestFlags->pBuffer[nBit >> 3] >> (nBit & 7)) & 1;
}

// Quest $ID: unless state 0, 1 or 13 of record $Q is set, set bit 14 of its state word and update the player.
// 0x$VA
int sub_$VA(D2GameStrc* pGame, D2UnitStrc* pPlayer)
{
    D2BitBufferStrc* pQuestFlags = (D2BitBufferStrc*)sub_000000014030DF30((Owner_14030DF30*)pGame, (Unit_14030DF30*)pPlayer);
    D2_ASSERT(pQuestFlags);
    if (!QuestRecord_GetBit(pQuestFlags, $Q, 0) && !QuestRecord_GetBit(pQuestFlags, $Q, 1) && !QuestRecord_GetBit(pQuestFlags, $Q, 13))
    {
        pQuestFlags->pBuffer[0x$B] |= 0x40;
        sub_000000014036BB80(pPlayer, $ID);
    }
    return 0;
}
CPP
