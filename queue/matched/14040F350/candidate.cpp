#include "D2Assert.h"

struct D2BitBufferStrc;
struct D2GameStrc;
struct D2UnitStrc;

struct Owner_14030DF30;
struct Unit_14030DF30;
void* sub_000000014030DF30(Owner_14030DF30* pOwner, Unit_14030DF30* pUnit);   // 0x000000014030DF30

// 0x000000014040F350
int sub_000000014040F350(D2GameStrc* pGame, D2UnitStrc* pPlayer)
{
    D2_ASSERT(((D2BitBufferStrc*)sub_000000014030DF30((Owner_14030DF30*)pGame, (Unit_14030DF30*)pPlayer)));
    return 0;
}
