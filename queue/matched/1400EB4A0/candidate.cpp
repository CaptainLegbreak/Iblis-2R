struct Room;
struct Coord { int x, y; };
struct DynamicPath { unsigned short ox, x, oy, y; };
struct StaticPath { char u0[0x10]; int x, y; };
struct D2UnitStrc { int type; char u4[0x34]; union { DynamicPath* path; StaticPath* stationary; }; };
extern int g_PlayerIndex;   // 0x0000000141DD2314
D2UnitStrc* sub_000000014006B290(int nId);   // 0x000000014006B290
Room* UNITS_GetRoom(D2UnitStrc*);   // 0x0000000140237CA0
struct Room_140263330;
unsigned short sub_0000000140263330(Room_140263330* pRoom, int nX, int nY, int nMask);   // 0x0000000140263330
Room* FreeCoordinatesImpl(Room*, Coord*, Coord*, int, unsigned, unsigned, int, int, int);   // 0x0000000140265040

inline int X(D2UnitStrc* u) { switch (u->type) { case 2: case 4: case 5: return u->stationary->x; } if (u->path) return u->path->x; return 0; }
inline int Y(D2UnitStrc* u) { switch (u->type) { case 2: case 4: case 5: return u->stationary->y; } if (u->path) return u->path->y; return 0; }

// Moves the given position (the unit's, or *pX/*pY when there is no unit) to a free spot near it in the player's room;
// returns null when it found one, else the unit unchanged.
// 0x00000001400EB4A0
D2UnitStrc* sub_00000001400EB4A0(D2UnitStrc* pUnit, int* pX, int* pY)
{
    Coord tCoord;
    if (pUnit)
    {
        tCoord.x = X(pUnit);
        tCoord.y = Y(pUnit);
    }
    else
    {
        tCoord.x = *pX;
        tCoord.y = *pY;
    }
    int nX = tCoord.x, nY = tCoord.y;
    D2UnitStrc* pPlayer = sub_000000014006B290(g_PlayerIndex);
    if (!pPlayer)
        return pUnit;
    Room* pRoom = UNITS_GetRoom(pPlayer);
    if (!pRoom)
        return pUnit;
    if (!sub_0000000140263330((Room_140263330*)pRoom, nX, nY, 1))
        return pUnit;
    if (!FreeCoordinatesImpl(pRoom, &tCoord, nullptr, 1, 1, 1, 0, 7, 1))
        return pUnit;
    *pX = tCoord.x;
    *pY = tCoord.y;
    return nullptr;
}
