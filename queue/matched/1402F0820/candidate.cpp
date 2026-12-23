// Complete primary Maze.cpp922 PlaceArcaneSanctuary. All60 array entries zeroed, including discarded-result gaps.
extern "C" void* memset(void*,int,unsigned long long);
using U32=unsigned;using U64=unsigned long long;
struct Seed{U32 low,high;};struct Preset{int id,picked;void*map;U64 flags;};struct Room{char p[0x40];Preset*preset;};struct Level{char p[0x10];Room*first;char q[0x1CC];Seed seed;};
Room* sub_00000001402F00D0(Room*,int,int); // 0x00000001402F00D0
struct Self_1402EFC30;
Self_1402EFC30* sub_00000001402EFC30(Self_1402EFC30* pSelf);   // 0x00000001402EFC30
inline U32 Roll(Seed*s){U64 n=s->high+0x6AC690C5ull*s->low;s->high=U32(n>>32);s->low=U32(n);return U32(n);}
inline Room* Adjacent(Room*r,int merge,int dir){Room*n=sub_00000001402F00D0(r,dir,merge);if(n){if(merge)((Room*)sub_00000001402EFC30((Self_1402EFC30*)r));((Room*)sub_00000001402EFC30((Self_1402EFC30*)n));}return n;}
inline void Picked(Room*r,int picked){r->preset->picked=picked;}
// 0x00000001402F0820
void sub_00000001402F0820(Level* pLevel)
{
    Room* pRooms[60];
    Room* pFirstRoomEx = pLevel->first;
    const int nRand = Roll(&pLevel->seed) & 3;
    int n = 0;

    memset(pRooms, 0, sizeof(pRooms));

    for (int i = 0; i < 4; ++i)
    {
        pRooms[n] = Adjacent(pFirstRoomEx, 1, i % 4);
        ++n;
        pRooms[n] = Adjacent(pRooms[n - 1], 1, i % 4);
        ++n;
        pRooms[n] = Adjacent(pRooms[n - 1], 1, (i + 3) % 4);
        ++n;
        pRooms[n] = Adjacent(pRooms[n - 1], 1, i % 4);
        ++n;
        pRooms[n] = Adjacent(pRooms[n - 1], 1, i % 4);
        ++n;
        pRooms[n] = Adjacent(pRooms[n - 1], 1, i % 4);
        ++n;
        pRooms[n] = Adjacent(pRooms[n - 1], 1, i % 4);
        ++n;
        pRooms[n] = Adjacent(pRooms[n - 1], 1, (i + 1) % 4);
        ++n;
        Adjacent(pRooms[n - 1], 1, i % 4);
        ++n;
        pRooms[n] = Adjacent(pRooms[n - 2], 1, (i + 1) % 4);
        ++n;
        pRooms[n] = Adjacent(pRooms[n - 1], 1, (i + 2) % 4);
        ++n;
        pRooms[n] = Adjacent(pRooms[n - 1], 1, (i + 2) % 4);
        ++n;
        Adjacent(pRooms[n - 1], 1, (i + 3) % 4);
        ++n;
        pRooms[n] = Adjacent(pRooms[n - 2], 1, (i + 2) % 4);
        ++n;
        pRooms[n] = Adjacent(pRooms[n - 1], 1, (i + 2) % 4);
        ++n;
    }

    for (int j = 0; j < 60; ++j)
    {
        if (pRooms[j])
        {
            Picked(pRooms[j], (j / 15 + nRand) % 4);
        }
    }

    Picked(pFirstRoomEx, 4);
}
