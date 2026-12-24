#include "D2Assert.h"
// Full primary Maze.cpp1316, one-slot modern parent call. Full known 32-entry contiguous preset source table below.
struct Placement{int from,to,picked,direction;};
struct Preset{int nLevelPrest;};struct Room{char p[0x40];Preset*pMaze;Room*pDrlgRoomNext;};struct Drlg{char p[0x120];int nStaffTombLevel;char q[0x750];int nBossTombLevel;};struct Level{char p[0x10];Room*ptRoomFirst;char q[0x1B0];Drlg*pDrlg;char r[0x28];int eLevelId;};
void sub_00000001402F15E0(Level*,const Placement*,int*); // 0x00000001402F15E0
extern const Placement g_000000014172FD20[32]={
{ 421, 451, -1, 3 },
{ 415, 449, -1, 0 },
{ 417, 450, -1, 1 },
{ 414, 448, -1, 2 },
{ 421, 479, -1, 3 },
{ 415, 477, -1, 0 },
{ 417, 478, -1, 1 },
{ 414, 476, -1, 2 },
{ 421, 475, -1, 3 },
{ 415, 473, -1, 0 },
{ 417, 474, -1, 1 },
{ 414, 472, -1, 2 },
{ 421, 467, -1, 3 },
{ 415, 465, -1, 0 },
{ 417, 466, -1, 1 },
{ 414, 464, -1, 2 },
{ 421, 459, -1, 3 },
{ 415, 457, -1, 0 },
{ 417, 458, -1, 1 },
{ 414, 456, -1, 2 },
{ 421, 455, -1, 3 },
{ 415, 453, -1, 0 },
{ 417, 454, -1, 1 },
{ 414, 452, -1, 2 },
{ 421, 463, -1, 3 },
{ 415, 461, -1, 0 },
{ 417, 462, -1, 1 },
{ 414, 460, -1, 2 },
{ 421, 471, -1, 3 },
{ 415, 469, -1, 0 },
{ 417, 470, -1, 1 },
{ 414, 468, -1, 2 }
}; // 0x000000014172FD20
// 0x00000001402F1970
void sub_00000001402F1970(Level* pLevel)
{
    Room* pDrlgRoom = pLevel->ptRoomFirst;
    Preset* pPreset = nullptr;
    for (; pDrlgRoom; pDrlgRoom = pDrlgRoom->pDrlgRoomNext)
    {
        pPreset = pDrlgRoom->pMaze;
        if (pPreset->nLevelPrest > 428)
        {
            break;
        }
    }

    int nRand;
    switch (pPreset->nLevelPrest)
    {
    case 446:
        nRand = 0;
        break;

    case 445:
        nRand = 1;
        break;

    case 447:
        nRand = 2;
        break;

    case 444:
        nRand = 3;
        break;

    default:
        D2_ASSERT(false);
    }

    if (pLevel->eLevelId >= 55 && pLevel->eLevelId <= 58)
    {
        sub_00000001402F15E0(pLevel, &g_000000014172FD20[0+nRand], &nRand);
    }

    if (pLevel->eLevelId == 57)
    {
        sub_00000001402F15E0(pLevel, &g_000000014172FD20[4+nRand], &nRand);
    }

    if (pLevel->eLevelId == 59 || pLevel->eLevelId == 61)
    {
        sub_00000001402F15E0(pLevel, &g_000000014172FD20[8+nRand], &nRand);
    }

    if (pLevel->eLevelId >= 66 && pLevel->eLevelId <= 72 && pLevel->eLevelId != pLevel->pDrlg->nStaffTombLevel)
    {
        sub_00000001402F15E0(pLevel, &g_000000014172FD20[8+nRand], &nRand);
    }

    if (pLevel->eLevelId == 59)
    {
        sub_00000001402F15E0(pLevel, &g_000000014172FD20[12+nRand], &nRand);
    }

    if (pLevel->eLevelId == 60)
    {
        sub_00000001402F15E0(pLevel, &g_000000014172FD20[16+nRand], &nRand);
    }

    if (pLevel->eLevelId == 59 || pLevel->eLevelId == 61)
    {
        sub_00000001402F15E0(pLevel, &g_000000014172FD20[20+nRand], &nRand);
    }

    if (pLevel->eLevelId == pLevel->pDrlg->nStaffTombLevel)
    {
        sub_00000001402F15E0(pLevel, &g_000000014172FD20[24+nRand], &nRand);
    }

    if (pLevel->eLevelId == pLevel->pDrlg->nBossTombLevel)
    {
        sub_00000001402F15E0(pLevel, &g_000000014172FD20[28+nRand], &nRand);
    }
}


