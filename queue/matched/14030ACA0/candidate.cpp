#include "D2Assert.h"
struct D2GameStrc;
struct D2ActiveRoomStrc { char unknown[0x54]; unsigned int nFlags; };
void sub_0000000140361CF0(D2GameStrc* pGame, D2ActiveRoomStrc* pRoom); // 0x0000000140361CF0
void sub_00000001403783B0(D2GameStrc* pGame, D2ActiveRoomStrc* pRoom); // 0x00000001403783B0
void sub_000000014037AFA0(D2GameStrc* pGame, D2ActiveRoomStrc* pRoom); // 0x000000014037AFA0
void sub_00000001403744B0(D2GameStrc* pGame, D2ActiveRoomStrc* pRoom); // 0x00000001403744B0
void sub_0000000140361520(D2GameStrc* pGame, D2ActiveRoomStrc* pRoom); // 0x0000000140361520
// 0x000000014030ACA0
void sub_000000014030ACA0(D2GameStrc* pGame, D2ActiveRoomStrc* pRoom)
{
    sub_0000000140361CF0(pGame, pRoom);
    D2_ASSERT(pRoom);
    if (!(pRoom->nFlags & 1))
    {
        sub_00000001403783B0(pGame, pRoom);
        sub_000000014037AFA0(pGame, pRoom);
        sub_00000001403744B0(pGame, pRoom);
        sub_0000000140361520(pGame, pRoom);
        pRoom->nFlags |= 3;
    }
    else if (!(pRoom->nFlags & 2))
    {
        sub_000000014037AFA0(pGame, pRoom);
        pRoom->nFlags |= 2;
    }
}
