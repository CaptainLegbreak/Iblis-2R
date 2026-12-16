#include "D2Assert.h"

typedef unsigned char uint8_t;

struct D2GameStrc;
struct D2UnitStrc;
struct D2BitBufferStrc
{
    uint8_t* pBuffer;                       // 0x00
};

struct Owner_14030DF30;
struct Unit_14030DF30;
void* sub_000000014030DF30(Owner_14030DF30* pGame, Unit_14030DF30* pPlayer);   // 0x000000014030DF30
void sub_000000014038A9F0(D2GameStrc* pGame, D2UnitStrc* pPlayer);   // 0x000000014038A9F0
void sub_000000014036BAF0(D2UnitStrc* pPlayer, int nValue);   // 0x000000014036BAF0

// Inlined across files (LTCG).
inline void QUESTRECORD_SetQuestState(D2BitBufferStrc* pQuestFlags, int nQuest, int nState)
{
    static const uint8_t gnMasks[8] = { 1, 2, 4, 8, 16, 32, 64, 128 };
    const int nBit = nQuest * 16 + nState;
    pQuestFlags->pBuffer[nBit >> 3] |= gnMasks[nBit & 7];
}

// 0x00000001403C5BC0
bool sub_00000001403C5BC0(D2GameStrc* pGame, D2UnitStrc* pPlayer)
{
    D2BitBufferStrc* pQuestFlags = (D2BitBufferStrc*)sub_000000014030DF30((Owner_14030DF30*)pGame, (Unit_14030DF30*)pPlayer);
    D2_ASSERT(pQuestFlags);
    QUESTRECORD_SetQuestState(pQuestFlags, 37, 7);
    sub_000000014038A9F0(pGame, pPlayer);
    sub_000000014036BAF0(pPlayer, 0x21);
    return true;
}
