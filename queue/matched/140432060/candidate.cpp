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

typedef int(*PartyCallback_0000000140432060)(D2GameStrc* pGame, D2UnitStrc* pUnit);

struct Owner_14030DF30;
struct Unit_14030DF30;
void* sub_000000014030DF30(Owner_14030DF30* pOwner, Unit_14030DF30* pUnit);   // 0x000000014030DF30
uint16_t sub_000000014037E960(void* pUnkD8, D2UnitStrc* pUnit);   // 0x000000014037E960
void sub_000000014037E200(D2GameStrc* pGame, uint16_t nPartyId, PartyCallback_0000000140432060 pfCallback, void* pArg);   // 0x000000014037E200
int sub_0000000140431FB0(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x0000000140431FB0

inline int QuestRecord_GetBit(D2BitBufferStrc* pQuestFlags, int nQuest, int nState)
{
    int nBit = nQuest * 16 + nState;
    return (pQuestFlags->pBuffer[nBit >> 3] >> (nBit & 7)) & 1;
}

// If state 13 of quest record 25 is set, run 0x0000000140431FB0 for every member of the player's party.
// 0x0000000140432060
int sub_0000000140432060(D2GameStrc* pGame, D2UnitStrc* pPlayer)
{
    D2BitBufferStrc* pQuestFlags = (D2BitBufferStrc*)sub_000000014030DF30((Owner_14030DF30*)pGame, (Unit_14030DF30*)pPlayer);
    D2_ASSERT(pQuestFlags);
    if (QuestRecord_GetBit(pQuestFlags, 25, 13) && pPlayer && pPlayer->pUnkD8 && pPlayer->dwUnitType == 0)
    {
        uint16_t nPartyId = sub_000000014037E960(pPlayer->pUnkD8, pPlayer);
        if (nPartyId != 0xFFFF)
            sub_000000014037E200(pGame, nPartyId, sub_0000000140431FB0, nullptr);
    }
    return 0;
}
