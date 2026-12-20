// Complete primaryMaze1266 Sewer presets; actual parent2F2B10 proves one Level* slot.
using U32=unsigned;using U64=unsigned long long;
struct Seed{U32 low,high;};struct Preset{int id,picked;void*map;U64 flags;};struct Room{char p[0x40];Preset*preset;};struct Level{char p[0x1E4];Seed pSeed;char q[0xC];int eLevelId;};struct Placement{int from,to,picked,direction;};
Room* sub_00000001402F1320(Level*); // 0x00000001402F1320
Room* sub_00000001402F1480(Level*); // 0x00000001402F1480
Room* sub_00000001402F00D0(Room*,int,int); // 0x00000001402F00D0
Room* sub_00000001402EFC30(Room*); // 0x00000001402EFC30
void sub_00000001402F15E0(Level*,const Placement*,int*); // 0x00000001402F15E0
extern const Placement g_000000014172F550[20]={{ 309, 335, -1, 3 },{ 303, 333, -1, 0 },{ 305, 334, -1, 1 },{ 302, 332, -1, 2 },{ 309, 340, -1, 3 },{ 303, 338, -1, 0 },{ 305, 339, -1, 1 },{ 302, 337, -1, 2 },{ 309, 348, -1, 3 },{ 303, 346, -1, 0 },{ 305, 347, -1, 1 },{ 302, 345, -1, 2 },{ 309, 344, -1, 3 },{ 303, 342, -1, 0 },{ 305, 343, -1, 1 },{ 302, 341, -1, 2 },{ 309, 352, -1, 3 },{ 303, 350, -1, 0 },{ 305, 351, -1, 1 },{ 302, 349, -1, 2 }}; // 0x000000014172F550
inline U32 MAZE_RollSeed(Seed*s){U64 n=s->high+0x6AC690C5ull*s->low;s->high=U32(n>>32);s->low=U32(n);return U32(n);}
inline Room* Adjacent(Room*r,int merge,int dir){Room*n=sub_00000001402F00D0(r,dir,merge);if(n){sub_00000001402EFC30(r);sub_00000001402EFC30(n);}return n;}
inline Room* Fixed(Room*r,int dir,int id,int picked,int reset){Room*n=sub_00000001402F00D0(r,dir,0);if(n){sub_00000001402EFC30(r);n->preset->flags|=2;n->preset->id=id;n->preset->picked=picked;}return n;}
// 0x00000001402F16F0
void sub_00000001402F16F0(Level* pLevel)
{
    const int nDirection = (2 * (MAZE_RollSeed(&pLevel->pSeed) & 1)) | 1;
    int nRand = MAZE_RollSeed(&pLevel->pSeed) & 3;

    switch (pLevel->eLevelId)
    {
    case 47:
    {
        Room* pDrlgRoom = sub_00000001402F1320(pLevel);
        pDrlgRoom = Adjacent(pDrlgRoom, 1, 1);
        pDrlgRoom = Adjacent(pDrlgRoom, 1, 1);
        Fixed(pDrlgRoom, 0, 333, 0, 1);

        pDrlgRoom = sub_00000001402F1480(pLevel);
        pDrlgRoom = Adjacent(pDrlgRoom, 1, 2);
        pDrlgRoom = Adjacent(pDrlgRoom, 1, 2);
        pDrlgRoom = Fixed(pDrlgRoom, nDirection, 336, 0, 1);
        Room* pLastRoomEx = sub_00000001402F00D0(pDrlgRoom, nDirection, 0);
        if (pLastRoomEx)
        {
            sub_00000001402EFC30(pLastRoomEx);
        }

        sub_00000001402F15E0(pLevel, &g_000000014172F550[4+nRand], &nRand);
        break;
    }
    case 48:
        sub_00000001402F15E0(pLevel, &g_000000014172F550[0+nRand], &nRand);
        sub_00000001402F15E0(pLevel, &g_000000014172F550[8+nRand], &nRand);
        sub_00000001402F15E0(pLevel, &g_000000014172F550[4+nRand], &nRand);
        break;

    case 49:
        sub_00000001402F15E0(pLevel, &g_000000014172F550[0+nRand], &nRand);
        sub_00000001402F15E0(pLevel, &g_000000014172F550[12+nRand], &nRand);
        break;

    case 65:
        sub_00000001402F15E0(pLevel, &g_000000014172F550[0+nRand], &nRand);
        sub_00000001402F15E0(pLevel, &g_000000014172F550[16+nRand], &nRand);
        break;

    default:
        break;
    }
}

