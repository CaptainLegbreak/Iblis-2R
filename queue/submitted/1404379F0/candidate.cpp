#include "D2Assert.h"

typedef unsigned char uint8_t;

struct D2GameStrc;
struct D2UnitStrc;

struct D2BitBufferStrc
{
    uint8_t* pBuffer;                       // 0x00
};

D2BitBufferStrc* sub_000000014030DF30(D2GameStrc* pGame, D2UnitStrc* pPlayer);   // 0x000000014030DF30

// 0x00000001404379F0
int sub_00000001404379F0(D2GameStrc* pGame, D2UnitStrc* pPlayer)
{
    D2BitBufferStrc* pQuestFlags = sub_000000014030DF30(pGame, pPlayer);
    D2_ASSERT(pQuestFlags);

    uint8_t* pRecord = pQuestFlags->pBuffer;
    uint8_t nFlags = pRecord[0x22];
    if (nFlags & 1)
        return 0;
    if (nFlags & 2)
        return 0;
    pRecord[0x23] |= 0x40;
    return 0;
}
