#include "D2Assert.h"

struct D2BitBufferStrc;
struct D2GameStrc;
struct D2UnitStrc;

D2BitBufferStrc* sub_000000014030DF30(D2GameStrc* pGame, D2UnitStrc* pPlayer);   // 0x000000014030DF30

// 0x000000014040F350
int sub_000000014040F350(D2GameStrc* pGame, D2UnitStrc* pPlayer)
{
    D2_ASSERT(sub_000000014030DF30(pGame, pPlayer));
    return 0;
}
