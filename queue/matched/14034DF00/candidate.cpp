// Positive fullsource identity: modern unpaired1404F2E40 +primary PlrMsg.cpp3339 PlayerChangeAct.
// Pure offline portal/level-warp gameplay; no message parsing or networking implementation.
#include "D2Assert.h"
struct D2ActiveRoomStrc;struct Level{char u0[0x1F8];int id;};
struct DrlgRoom{char u0[0x90];Level*level;};
struct D2ActiveRoomStrc{char u0[0x18];DrlgRoom*drlg;};
struct DynamicPath{unsigned short ox,x,oy,y;};
struct StaticPath{char u0[0x10];int x,y;};
struct D2UnitStrc{int type;char u4[0x34];union{DynamicPath*path;StaticPath*stationary;};};
struct Game{char u0[0x106];unsigned char version;};
// Non-original names for actual current dataset town-record physicalprefix: town level DWORD0, record stride8C, list pointer100.
// This is D2R's source-backed Dungeon town lookup replacing classic gnTownLevelIdsByAct[], not a recovered original type name.
struct TownRecord{int town;char u4[0x88];};
struct Tables{char u0[0x100];TownRecord*towns;};
struct D2DataTablesSlotStrc{Tables*tables;void*unused;};
extern D2DataTablesSlotStrc g_aDataTables[]; // 0x0000000141E14C40
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc*); // 0x000000014027EBF0
unsigned char DATATBLS_GetActFromLevel(unsigned char,int); // 0x00000001402593D0
void sub_0000000140338100(Game*,D2UnitStrc*,int,int); // 0x0000000140338100
int sub_00000001403B4430(Game*,D2UnitStrc*,D2ActiveRoomStrc*,int,int,int,D2UnitStrc**,int,int,int); // 0x00000001403B4430
inline int LevelId(D2ActiveRoomStrc*r){if(!r)return 0;return r->drlg->level->id;}
inline int Town(unsigned char version,unsigned char act){D2_ASSERT(version>=1&&version<=3);return g_aDataTables[version].tables->towns[act].town;}
inline int X(D2UnitStrc*u){switch(u->type){case 2:case 4:case 5:return u->stationary->x;}if(u->path)return u->path->x;return 0;}
inline int Y(D2UnitStrc*u){switch(u->type){case 2:case 4:case 5:return u->stationary->y;}if(u->path)return u->path->y;return 0;}
// 0x000000014034DF00
void sub_000000014034DF00(Game*g,D2UnitStrc*u,int destination,int tile){
 unsigned char destAct=DATATBLS_GetActFromLevel(g->version,destination);
 auto room=UNITS_GetRoom(u);unsigned char sourceAct=DATATBLS_GetActFromLevel(g->version,LevelId(room));
 if(!destination){int town=Town(g->version,sourceAct);sub_0000000140338100(g,u,town,tile);return;}
 if(destAct==sourceAct){int x=X(u)-5;int y=Y(u);sub_00000001403B4430(g,u,room,x,y,destination,nullptr,59,0,0);}else sub_0000000140338100(g,u,destination,tile);
}
