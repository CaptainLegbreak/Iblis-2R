// Source: complete primary Maze.cpp874 InitFirstMazeRoom; modern two-slot caller proven by MazeLevelGenerate.
using U32=unsigned;using U64=unsigned long long;
struct Seed{U32 low,high;};struct Preset{int id,picked;void*map;U64 flags;};struct Room{char p[0x40];Preset*preset;};struct Level{char p[0x10];Room*first;char q[0x1CC];Seed seed;};
Room* sub_00000001402F00D0(Room*,int,int); // 0x00000001402F00D0
struct Self_1402EFC30;
Self_1402EFC30* sub_00000001402EFC30(Self_1402EFC30* pSelf);   // 0x00000001402EFC30
inline U32 Roll(Seed*s){U64 n=s->high+0x6AC690C5ull*s->low;s->high=U32(n>>32);s->low=U32(n);return U32(n);}
inline Room* Adjacent(Room*r,int merge,int dir){Room*n=sub_00000001402F00D0(r,dir,merge);if(n){((Room*)sub_00000001402EFC30((Self_1402EFC30*)r));((Room*)sub_00000001402EFC30((Self_1402EFC30*)n));}return n;}
inline void SetPreset(Room*r,int id,int picked){Preset*p=r->preset;p->id=id;p->picked=picked;p->flags|=2;}
// 0x00000001402F0550
void sub_00000001402F0550(Level*l,int first){Room*r=l->first;if(first){Adjacent(r,1,1);Adjacent(r,1,2);Adjacent(r,1,3);Adjacent(r,1,0);SetPreset(r,290,-1);}else if(Roll(&l->seed)&1){Adjacent(r,1,0);Adjacent(r,1,2);SetPreset(r,288,-1);}else{Adjacent(r,1,1);Adjacent(r,1,3);SetPreset(r,289,-1);}}
