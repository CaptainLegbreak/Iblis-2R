// 0x0000000140412C80  Source/D2Game/Player/PlrMsgCheats.cpp
// The cheat table's "serverstate" entry (D2R-only): for every cell of a 20 x 20 square around the player, finds a
// ground item there (0x14043DE10) and creates its copy at the found position (0x140490410, kind 12). Handler
// signature as the cheat table's other entries use it: (game, player, arguments).
struct D2GameStrc;
struct D2UnitStrc;
struct D2ActiveRoomStrc;

struct D2CoordStrc
{
    int nX;                                          // +0x00
    int nY;                                          // +0x04
};

void UNITS_GetCoords(D2UnitStrc* pUnit, D2CoordStrc* pCoords); // 0x000000014034A040
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x000000014034B440
D2UnitStrc* sub_000000014043DE10(D2GameStrc* pGame, D2ActiveRoomStrc* pRoom, D2CoordStrc* pCoords, D2CoordStrc* pFound, unsigned char nFlag);   // 0x000000014043DE10
void sub_0000000140490410(int nUnitType, int nClassId, int nX, int nY, D2GameStrc* pGame, D2UnitStrc* pSource, unsigned short nFlags, int nKind, int nArg8, void* pArg9);   // 0x0000000140490410

// 0x0000000140412C80
int PLRMSGCHEATS_CheatServerstate(D2GameStrc* pGame, D2UnitStrc* pPlayer, const char* szArgs)
{
    for (int nY = -10; nY < 10; ++nY)
    {
        for (int nX = -10; nX < 10; ++nX)
        {
            D2CoordStrc tCoords;
            UNITS_GetCoords(pPlayer, &tCoords);
            tCoords.nX += nX;
            tCoords.nY += nY;
            D2CoordStrc tFound;
            D2UnitStrc* pItem = sub_000000014043DE10(pGame, UNITS_GetRoom(pPlayer), &tCoords, &tFound, 1);
            if (pItem)
            {
                sub_0000000140490410(1, 0, tFound.nX, tFound.nY, pGame, pItem, 1, 12, 0, nullptr);
            }
        }
    }

    return 1;
}
