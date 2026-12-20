// Complete primary Maze.cpp1631. Named modern prefixes established by full MazeLevelGenerate caller.
using U32=unsigned;using U64=unsigned long long;
struct Seed{U32 low,high;};struct Preset{int nLevelPrest,nPickedFile;void*map;U64 dwFlags;};struct Room{char p[0x40];Preset*pMaze;Room*pDrlgRoomNext;};struct Level{char p[8];int nRooms;char pad[4];Room*ptRoomFirst;char q[0x1C8];int nLevelType;Seed pSeed;char r[0xC];int eLevelId;};
#define D2_MAX(a,b) (((a)>(b))?(a):(b))
inline U32 SEED_RollRandomNumber(Seed*s){U64 n=U64(s->high)+U64(s->low)*0x6AC690C5;s->high=U32(n>>32);s->low=U32(n);return U32(n);}
// 0x00000001402F23A0
void sub_00000001402F23A0(Level* pLevel)
{
    int nLevelPrestId;
    switch (pLevel->nLevelType)
    {
    case 3:
        nLevelPrestId = 52;
        break;

    case 4:
        nLevelPrestId = 108;
        break;

    case 7:
        nLevelPrestId = 167;
        break;

    case 8:
        nLevelPrestId = 205;
        break;

    case 10:
        nLevelPrestId = 257;
        break;

    case 13:
        nLevelPrestId = 301;
        break;

    case 17:
        nLevelPrestId = 413;
        break;

    case 22:
        nLevelPrestId = 753;
        break;

    case 24:
        nLevelPrestId = 664;
        break;

    case 25:
        nLevelPrestId = 704;
        break;

    default:
        return;
    }

    if (pLevel->eLevelId == 8)
    {
        return;
    }

    int aSlots[15] = { 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14 };
    int nIndex = SEED_RollRandomNumber(&pLevel->pSeed) % 15;
    int nRemaining = D2_MAX(pLevel->nRooms / 5 + 1, 2);
    int nTries = 2 * pLevel->nRooms;

    for (int i = 0; i < 15; ++i)
    {
        const int nFirst = SEED_RollRandomNumber(&pLevel->pSeed) % 15;
        const int nSecond = SEED_RollRandomNumber(&pLevel->pSeed) % 15;
        const int nSlot = aSlots[nFirst];
        aSlots[nFirst] = aSlots[nSecond];
        aSlots[nSecond] = nSlot;
    }

    while (nRemaining && nTries)
    {
        const int nPreset = nLevelPrestId + aSlots[nIndex];
        const int nNewPreset = nLevelPrestId + aSlots[nIndex] + 15;
        for (Room* pRoom = pLevel->ptRoomFirst; pRoom; pRoom = pRoom->pDrlgRoomNext)
        {
            if ((~(pRoom->pMaze->dwFlags >> 1) & 1) && pRoom->pMaze->nLevelPrest == nPreset)
            {
                Preset* pMaze = pRoom->pMaze;
                pMaze->dwFlags |= 2;
                --nRemaining;
                pMaze->nLevelPrest = nNewPreset;
                pMaze->nPickedFile = -1;
                break;
            }
        }

        --nTries;
        ++nIndex;
        nIndex -= nIndex / 15 * 15;
    }
}

