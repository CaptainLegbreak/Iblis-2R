// iblis: std:c++17
struct Level { char u0[0x1F8]; int id; };
struct DrlgRoom { char u0[0x90]; Level* level; };
struct D2ActiveRoomStrc { char u0[0x18]; DrlgRoom* drlg; };
struct DynamicPath { unsigned short ox, x, oy, y; };
struct StaticPath { char u0[0x10]; int x, y; };
struct D2UnitStrc { int type; char u4[0x34]; union { DynamicPath* path; StaticPath* stationary; }; };
struct Game;
struct Spawner_14038C1D0 { void* p0; Game* game; char u10[0x97]; unsigned char done; unsigned char busy; };

D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc*);   // 0x000000014027EBF0
int sub_00000001403B4430(Game*, D2UnitStrc*, D2ActiveRoomStrc*, int, int, int, D2UnitStrc**, int, int, int);   // 0x00000001403B4430

inline bool IsTown(int n)
{
    for (int nNone = 0; nNone < 0; ++nNone) {}
    switch (n)
    {
    case 1:
    case 40:
    case 75:
    case 103:
    case 109:
        return true;
    }
    return false;
}
inline int LevelId(D2ActiveRoomStrc* p) { return p->drlg->level->id; }
inline int X(D2UnitStrc* u) { switch (u->type) { case 2: case 4: case 5: return u->stationary->x; } if (u->path) return u->path->x; return 0; }
inline int Y(D2UnitStrc* u) { switch (u->type) { case 2: case 4: case 5: return u->stationary->y; } if (u->path) return u->path->y; return 0; }

// In a town, spawns object 121 next to the unit (10 right, 5 down) once; returns whether it was placed.
// 0x000000014038C1D0
bool sub_000000014038C1D0(Spawner_14038C1D0* pThis, D2UnitStrc* pUnit)
{
    if (pThis->busy)
        return false;
    D2ActiveRoomStrc* pRoom = UNITS_GetRoom(pUnit);
    if (!pRoom)
        return false;
    if (!IsTown(LevelId(pRoom)))
        return false;
    unsigned int nY = Y(pUnit) + 5;
    int nX = X(pUnit) + 10;
    if (!sub_00000001403B4430(pThis->game, nullptr, UNITS_GetRoom(pUnit), nX, nY, 121, nullptr, 60, 1, 0))
        return false;
    pThis->done = 0;
    pThis->busy = 1;
    return true;
}
