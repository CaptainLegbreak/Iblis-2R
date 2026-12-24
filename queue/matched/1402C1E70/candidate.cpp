#include "D2Assert.h"
struct D2GameStrc;
struct D2ActiveRoomStrc { char unknown[0x54]; unsigned int nFlags; };
void sub_00000001403168C0(D2GameStrc* pGame, D2ActiveRoomStrc* pRoom); // 0x00000001403168C0
void sub_000000014032CCC0(D2GameStrc* pGame, D2ActiveRoomStrc* pRoom); // 0x000000014032CCC0
void sub_000000014032F8B0(D2GameStrc* pGame, D2ActiveRoomStrc* pRoom); // 0x000000014032F8B0
void sub_0000000140329060(D2GameStrc* pGame, D2ActiveRoomStrc* pRoom); // 0x0000000140329060
void sub_0000000140315FF0(D2GameStrc* pGame, D2ActiveRoomStrc* pRoom); // 0x0000000140315FF0
// 0x00000001402C1E70
void sub_00000001402C1E70(D2GameStrc* pGame, D2ActiveRoomStrc* pRoom)
{
    sub_00000001403168C0(pGame, pRoom);
    D2_ASSERT(pRoom);
    if (!(pRoom->nFlags & 1))
    {
        sub_000000014032CCC0(pGame, pRoom);
        sub_000000014032F8B0(pGame, pRoom);
        sub_0000000140329060(pGame, pRoom);
        sub_0000000140315FF0(pGame, pRoom);
        pRoom->nFlags |= 3;
    }
    else if (!(pRoom->nFlags & 2))
    {
        sub_000000014032F8B0(pGame, pRoom);
        pRoom->nFlags |= 2;
    }
}
