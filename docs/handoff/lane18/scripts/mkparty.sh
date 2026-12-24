#!/bin/bash
# usage: mkparty.sh VA16 QUEST CBVA16  (state 13 of QUEST set: run CB for every member of the player's party)
VA=$1; Q=$2; CB=$3
cat <<CPP
#include "D2Assert.h"

typedef unsigned char uint8_t;
typedef unsigned short uint16_t;

struct D2GameStrc;
struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    char unk0x04[0xD8 - 0x04];
    void* pUnkD8;                           // 0xD8
};
struct D2BitBufferStrc
{
    uint8_t* pBuffer;                       // 0x00
};

typedef int(*PartyCallback_$VA)(D2GameStrc* pGame, D2UnitStrc* pUnit);

struct Owner_1402C4E80;
struct Unit_1402C4E80;
void* sub_00000001402C4E80(Owner_1402C4E80* pOwner, Unit_1402C4E80* pUnit);   // 0x00000001402C4E80
uint16_t sub_00000001403330E0(void* pUnkD8, D2UnitStrc* pUnit);   // 0x00000001403330E0
void sub_0000000140332B40(D2GameStrc* pGame, uint16_t nPartyId, PartyCallback_$VA pfCallback, void* pArg);   // 0x0000000140332B40
int sub_$CB(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x$CB

inline int QuestRecord_GetBit(D2BitBufferStrc* pQuestFlags, int nQuest, int nState)
{
    int nBit = nQuest * 16 + nState;
    return (pQuestFlags->pBuffer[nBit >> 3] >> (nBit & 7)) & 1;
}

// If state 13 of quest record $Q is set, run 0x$CB for every member of the player's party.
// 0x$VA
int sub_$VA(D2GameStrc* pGame, D2UnitStrc* pPlayer)
{
    D2BitBufferStrc* pQuestFlags = (D2BitBufferStrc*)sub_00000001402C4E80((Owner_1402C4E80*)pGame, (Unit_1402C4E80*)pPlayer);
    D2_ASSERT(pQuestFlags);
    if (QuestRecord_GetBit(pQuestFlags, $Q, 13) && pPlayer && pPlayer->pUnkD8 && pPlayer->dwUnitType == 0)
    {
        uint16_t nPartyId = sub_00000001403330E0(pPlayer->pUnkD8, pPlayer);
        if (nPartyId != 0xFFFF)
            sub_0000000140332B40(pGame, nPartyId, sub_$CB, nullptr);
    }
    return 0;
}
CPP
