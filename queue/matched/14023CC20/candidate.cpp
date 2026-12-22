#include "D2Assert.h"
struct Drlg { char pad00[0x110]; unsigned char nFlags; };
struct RoomEx;
struct Level { char pad00[0x10]; RoomEx* pFirstRoom; char pad18[0x1B0]; Drlg* pDrlg; char pad1D0[0x28]; int nId; };
struct RoomEx { char pad00[0x48]; RoomEx* pNext; int nFlags; char pad54[0x1C]; unsigned char nStatus; char pad71[0x1F]; Level* pLevel; };
struct ActiveRoom { char pad00[0x18]; RoomEx* pRoomEx; };
struct Act { char pad00[0x80]; int n80; };

inline bool IsTown(int nId) { switch (nId) { case 1: case 40: case 75: case 103: case 109: return true; default: return false; } }

inline int CanFree(RoomEx* pRoomEx)
{
    if (pRoomEx->nFlags & 0x400000)
        return 0;
    Level* pLevel = pRoomEx->pLevel;
    D2_ASSERT(pLevel);
    D2_ASSERT(pLevel->pDrlg);
    D2_ASSERT(!(pLevel->pDrlg->nFlags & 1));
    if (pRoomEx->nStatus <= 1)
        return 0;
    if (IsTown(pLevel->nId) || pLevel->nId == 120 || pLevel->nId == 137)
        for (RoomEx* pOther = pLevel->pFirstRoom; pOther; pOther = pOther->pNext)
            if (pOther->nStatus <= 1)
                return 0;
    return 1;
}
// Whether the room may be freed: it isn't pinned (flag 0x400000) and has no clients in range, and in a town (or levels 120
// and 137) no other room of the level has either.
// 0x000000014023CC20
int sub_000000014023CC20(Act* pAct, ActiveRoom* pRoom)
{
    D2_ASSERT(pAct);
    D2_ASSERT(pAct->n80 == 0);
    D2_ASSERT(pRoom);
    return CanFree(pRoom->pRoomEx);
}
