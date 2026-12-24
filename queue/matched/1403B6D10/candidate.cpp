#include "D2Assert.h"

struct D2BitBufferStrc;
struct D2GameStrc;
struct D2UnitStrc;

struct Owner_1402C4E80;
struct Unit_1402C4E80;
void* sub_00000001402C4E80(Owner_1402C4E80* pOwner, Unit_1402C4E80* pUnit);   // 0x00000001402C4E80

// 0x00000001403B6D10
int sub_00000001403B6D10(D2GameStrc* pGame, D2UnitStrc* pPlayer)
{
    D2_ASSERT(((D2BitBufferStrc*)sub_00000001402C4E80((Owner_1402C4E80*)pGame, (Unit_1402C4E80*)pPlayer)));
    return 0;
}
