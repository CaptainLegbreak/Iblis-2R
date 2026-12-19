#include "D2Assert.h"
struct Game;struct Stats{char p[0x1C];int flags;};struct Unit{int type;char p[0x84];Stats* stats;char p90[0x12D];unsigned char version;};
struct Tables{char p[0x2D0];int count;};struct Slot{Tables* data;void* unused;};extern Slot g_aDataTables[]; // 0x0000000141E14C40
// iblis: differs equivalent canonical16B table slot view and actual state-countDWORD2D0.
void sub_0000000140444E20(Game*,Unit*); // 0x0000000140444E20
void sub_000000014047CA20(Game*,Unit*); // 0x000000014047CA20
int sub_0000000140378850(Game*,Unit*); // 0x0000000140378850
void sub_00000001403E1E20(Game*,Unit*); // 0x00000001403E1E20
inline int Type(Unit*u){if(u)return u->type;return 6;}
__forceinline int Count(unsigned char v){D2_ASSERT(v>=1&&v<=3);return g_aDataTables[v].data->count;}
// Actual source StateCheck mask, internal conditional view; trailing state words from source StatListEx dynamic flags atB30.
__forceinline bool State(Unit*u,int state){switch(Type(u)){case 0:case 1:case 3:if(state>=0&&state<Count(u->version)){auto s=u->stats;return s&&s->flags<0&&((reinterpret_cast<unsigned*>(reinterpret_cast<char*>(s)+0xB30)[state>>5]&(1u<<(state&31)))!=0);}}return false;}
// Complete primary MonsterMode.cpp2093 UpdateWalk, exact source-known Blaze13/SpiderLay22 and ordinary path/end callbacks.
// 0x00000001403E3790
int sub_00000001403E3790(Game* game,Unit* unit){if(State(unit,13))sub_0000000140444E20(game,unit);if(State(unit,22))sub_000000014047CA20(game,unit);if(sub_0000000140378850(game,unit)==2){sub_00000001403E1E20(game,unit);return 2;}return 1;}
