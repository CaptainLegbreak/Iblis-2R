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

typedef int(*PartyCallback_00000001403E6070)(D2GameStrc* pGame, D2UnitStrc* pUnit);

struct Owner_1402C4E80;
struct Unit_1402C4E80;
void* sub_00000001402C4E80(Owner_1402C4E80* pOwner, Unit_1402C4E80* pUnit);   // 0x00000001402C4E80
uint16_t PartyId(void* pUnkD8, D2UnitStrc* pUnit);   // 0x00000001403330E0
void IterateParty(D2GameStrc* pGame, uint16_t nPartyId, PartyCallback_00000001403E6070 pfCallback, void* pArg);   // 0x0000000140332B40
int sub_00000001403E5FC0(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x00000001403E5FC0

inline int QuestRecord_GetBit(D2BitBufferStrc* pQuestFlags, int nQuest, int nState)
{
    int nBit = nQuest * 16 + nState;
    return (pQuestFlags->pBuffer[nBit >> 3] >> (nBit & 7)) & 1;
}

// If state 13 of quest record 25 is set, run 0x00000001403E5FC0 for every member of the player's party.
// 0x00000001403E6070
int sub_00000001403E6070(D2GameStrc* pGame, D2UnitStrc* pPlayer)
{
    D2BitBufferStrc* pQuestFlags = (D2BitBufferStrc*)sub_00000001402C4E80((Owner_1402C4E80*)pGame, (Unit_1402C4E80*)pPlayer);
    D2_ASSERT(pQuestFlags);
    if (QuestRecord_GetBit(pQuestFlags, 25, 13) && pPlayer && pPlayer->pUnkD8 && pPlayer->dwUnitType == 0)
    {
        uint16_t nPartyId = PartyId(pPlayer->pUnkD8, pPlayer);
        if (nPartyId != 0xFFFF)
            IterateParty(pGame, nPartyId, sub_00000001403E5FC0, nullptr);
    }
    return 0;
}
