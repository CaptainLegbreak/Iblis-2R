#include "D2Assert.h"

typedef unsigned char uint8_t;

struct D2GameStrc;
struct D2UnitStrc;
struct D2BitBufferStrc
{
    uint8_t* pBuffer;                       // 0x00
};

struct Owner_1402C4E80;
struct Unit_1402C4E80;
void* sub_00000001402C4E80(Owner_1402C4E80* pGame, Unit_1402C4E80* pPlayer);   // 0x00000001402C4E80
void sub_000000014033F400(D2GameStrc* pGame, D2UnitStrc* pPlayer);   // 0x000000014033F400
void sub_0000000140320700(D2UnitStrc* pPlayer, int nValue);   // 0x0000000140320700

// Inlined across files (LTCG).
inline void QUESTRECORD_SetQuestState(D2BitBufferStrc* pQuestFlags, int nQuest, int nState)
{
    static const uint8_t gnMasks[8] = { 1, 2, 4, 8, 16, 32, 64, 128 };
    const int nBit = nQuest * 16 + nState;
    pQuestFlags->pBuffer[nBit >> 3] |= gnMasks[nBit & 7];
}

// 0x0000000140379F20
bool sub_0000000140379F20(D2GameStrc* pGame, D2UnitStrc* pPlayer)
{
    D2BitBufferStrc* pQuestFlags = (D2BitBufferStrc*)sub_00000001402C4E80((Owner_1402C4E80*)pGame, (Unit_1402C4E80*)pPlayer);
    D2_ASSERT(pQuestFlags);
    QUESTRECORD_SetQuestState(pQuestFlags, 37, 7);
    sub_000000014033F400(pGame, pPlayer);
    sub_0000000140320700(pPlayer, 0x21);
    return true;
}
