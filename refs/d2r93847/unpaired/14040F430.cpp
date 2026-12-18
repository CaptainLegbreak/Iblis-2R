// 0x000000014040F430  Source/D2Game/Player/PlrMsgCheats.cpp
// The "freeze" cheat handler: the first letter of its argument picks a kind (A 0, L 1, H 3, M 4, S 5, R 6, U 7;
// any other refuses), and 0x140440000 makes the item of that kind at the player's position in the player's room.
// Unless cheat items are saved (sgfSaveCheatItems, 0x14238CFDA), the item gets flag 0x8000. Handler signature as
// the cheat table's other entries use it: (game, player, arguments).
#include "D2Assert.h"

struct D2GameStrc;
struct D2UnitStrc;
struct D2ActiveRoomStrc;

struct D2CoordStrc
{
    int nX;                                          // +0x00
    int nY;                                          // +0x04
};

extern bool g_000000014238CFDA;   // 0x000000014238CFDA

void UNITS_GetCoords(D2UnitStrc* pUnit, D2CoordStrc* pCoords); // 0x000000014034A040
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x000000014034B440
D2UnitStrc* sub_0000000140440000(D2GameStrc* pGame, D2ActiveRoomStrc* pRoom, D2CoordStrc* pCoords, int nArg, int nKind);   // 0x0000000140440000
void sub_000000014034E140(D2UnitStrc* pItem, int nFlag, int bSet);   // 0x000000014034E140

// 0x000000014040F430
int PLRMSGCHEATS_CheatFreeze(D2GameStrc* pGame, D2UnitStrc* pPlayer, const char* szArgs)
{
    int nKind = 0;
    switch (szArgs[0])
    {
    case 'M':
    case 'm':
        nKind = 4;
        break;

    case 'R':
    case 'r':
        nKind = 6;
        break;

    case 'U':
    case 'u':
        nKind = 7;
        break;

    case 'H':
    case 'h':
        nKind = 3;
        break;

    case 'S':
    case 's':
        nKind = 5;
        break;

    case 'L':
    case 'l':
        nKind = 1;
        break;

    case 'A':
    case 'a':
        break;

    default:
        return 0;
    }

    D2CoordStrc tCoords;
    UNITS_GetCoords(pPlayer, &tCoords);
    D2UnitStrc* pItem = sub_0000000140440000(pGame, UNITS_GetRoom(pPlayer), &tCoords, 0, nKind);
#line 3767 "D2Game\\src\\Player\\PlrMsgCheats.cpp"
    D2_ASSERT(pItem);
    if (!g_000000014238CFDA)
    {
        sub_000000014034E140(pItem, 0x8000, 1);
    }

    return 1;
}
