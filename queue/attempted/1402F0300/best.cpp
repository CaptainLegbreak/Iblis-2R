// Non-original named x64 prefixes bound by the complete Maze.cpp807 antecedent and current MazeLevelGenerate caller.
using U32=unsigned; using U64=unsigned long long;
struct Seed{U32 low,high;};
struct Maze{int pad;int rooms[3];};
struct Drlg{char p[0x120];int staff;char q[0x70C];unsigned char difficulty;char r[0x43];int boss;};
struct Preset{int id,picked;void*map;U64 flags;};
struct Level;
struct Room{char p[0x30];Seed seed;char q[8];Preset*preset;Room*next;};
struct Level{char p[8];int count;char q[4];Room*first;Maze*maze;char r[0x1A8];Drlg*drlg;char s[0x14];Seed seed;char t[0xC];int id;};
Room* sub_00000001402F00D0(Room*,int,int); // 0x00000001402F00D0
Room* sub_00000001402EFC30(Room*); // 0x00000001402EFC30
inline U32 Roll(Seed*s){U64 n=s->high+0x6AC690C5ull*s->low;s->high=U32(n>>32);s->low=U32(n);return U32(n);}
inline U32 Limited(Seed*s,int maximum){if(maximum<=0)return 0;if((maximum-1)&maximum)return Roll(s)%maximum;return Roll(s)&(maximum-1);}
inline Room* RandomRoom(Level*l){int i=Limited(&l->seed,l->count);Room*r=l->first;for(;i;--i)r=r->next;return r;}
// Labelled low-DWORD truth-value view of the actual U64 flag field; bit1 is the sole observed input.
inline U64 ShiftFlags(Room*r){return U64(U32(r->preset->flags))>>1;} inline int HasMap(Room*r){return ~int(ShiftFlags(r))&1;}
inline Room* Adjacent(Room*r,int merge,int dir){Room*n=sub_00000001402F00D0(r,dir,merge);if(n){sub_00000001402EFC30(r);sub_00000001402EFC30(n);}return n;}
// 0x00000001402F0300
void sub_00000001402F0300(Level*l){int rooms=l->maze->rooms[l->drlg->difficulty];if(l->id==l->drlg->staff)rooms*=3;if(l->id==l->drlg->boss)rooms*=2;while(l->count<rooms){Room*r=RandomRoom(l);int direction=Roll(&r->seed)&3;if(HasMap(r))Adjacent(r,1,direction);}}

