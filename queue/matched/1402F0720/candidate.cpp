// Fresh full primaryMaze.cpp903 Tomb/Baal previous-room placement; old anonymous U64 loop/AI model replaced by actual typed helper/INT source.
using U32=unsigned;using U64=unsigned long long;
struct Seed{U32 low,high;};struct Preset{int id,picked;void*map;U64 flags;};struct Room{char p[0x40];Preset*preset;};struct Level{char p[0x10];Room*first;char q[0x1C8];int type;Seed seed;};
Room* sub_00000001402F00D0(Room*,int,int); // 0x00000001402F00D0
struct Self_1402EFC30;
Self_1402EFC30* sub_00000001402EFC30(Self_1402EFC30* pSelf);   // 0x00000001402EFC30
extern const int g_0000000141730358[4][2]={{447,1075},{444,1077},{446,1076},{445,1074}}; // 0x0000000141730358
inline U32 Roll(Seed*s){U64 n=s->high+0x6AC690C5ull*s->low;s->high=U32(n>>32);s->low=U32(n);return U32(n);}
inline Room* Adjacent(Room*r,int merge,int direction){Room*n=sub_00000001402F00D0(r,direction,merge);if(n){((Room*)sub_00000001402EFC30((Self_1402EFC30*)r));((Room*)sub_00000001402EFC30((Self_1402EFC30*)n));}return n;}
inline void SetPreset(Room*r,int id,int picked){Preset*p=r->preset;p->id=id;p->picked=picked;p->flags|=2;}
// 0x00000001402F0720
void sub_00000001402F0720(Level*l){Room*r=l->first;int direction=Roll(&l->seed)&3;for(int i=0;i<3;++i){Adjacent(r,1,direction);direction=(direction+1)%4;}switch(l->type){case 17:SetPreset(r,g_0000000141730358[direction][0],-1);break;case 34:SetPreset(r,g_0000000141730358[direction][1],-1);break;}}

