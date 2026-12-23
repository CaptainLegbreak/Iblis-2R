#include "D2Assert.h"
struct D2GameStrc;
struct D2BitBufferStrc
{
    unsigned char* pBuffer;
};
struct Unit_14038A150
{
    int dwUnitType;                         // 0x00
    char unk0x04[0xD8 - 0x04];
    void* pD8;                              // 0xD8
};
D2BitBufferStrc* sub_000000014030DF30(D2GameStrc* pGame, Unit_14038A150* pPlayer);   // 0x000000014030DF30
// iblis: differs the entry it returns is the player's quest flag buffer, read here through its buffer pointer
unsigned short PartyId(void* pD8, Unit_14038A150* pPlayer);   // 0x000000014037E960
struct D2UnitStrc;
void IterateParty(D2GameStrc* pGame, unsigned short nId, int (*pfnCallback)(D2GameStrc*, D2UnitStrc*), void* pArg);   // 0x000000014037E200
int sub_00000001403891B0(D2GameStrc* pGame, Unit_14038A150* pPlayer, void* pArg);   // 0x00000001403891B0

// QUESTRECORD_GetQuestState, inlined across files by LTCG.
inline int QUESTRECORD_GetQuestState(D2BitBufferStrc* pQuestFlags, int nQuest, int nState)
{
    static const int gnMasks[8] = { 1, 2, 4, 8, 16, 32, 64, 128 };
    const int nBit = nQuest * 16 + nState;
    return (pQuestFlags->pBuffer[nBit >> 3] & gnMasks[nBit & 7]) != 0;
}

// Quest 37: once its state 13 is set, runs 0x1403891B0 for the group the player unit belongs to.
// 0x000000014038A150
int sub_000000014038A150(D2GameStrc* pGame, Unit_14038A150* pPlayer)
{
    D2BitBufferStrc* pQuestFlags = sub_000000014030DF30(pGame, pPlayer);
    D2_ASSERT(pQuestFlags);
    if (QUESTRECORD_GetQuestState(pQuestFlags, 37, 13) && pPlayer && pPlayer->pD8 && pPlayer->dwUnitType == 0)
    {
        unsigned short nId = PartyId(pPlayer->pD8, pPlayer);
        if (nId != 0xFFFF)
            IterateParty(pGame, nId, reinterpret_cast<int(*)(D2GameStrc*,D2UnitStrc*)>(sub_00000001403891B0), nullptr);
    }
    return 0;
}
