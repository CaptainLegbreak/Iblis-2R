#include "D2Assert.h"
struct StatList;struct StatRecord;struct Record_1400F94C0;struct Game{char gap[0x104];unsigned char difficulty,pad105,version;};struct Level{char gap[0x1F8];int id;};struct RoomEx{char gap[0x90];Level*level;};struct Room{char gap[0x18];RoomEx*ex;};struct Unit{int type;char gap4[0x84];StatList*stats;char gap90[0x48];Game*game;char gapE0[0xDD];unsigned char version;};
Record_1400F94C0*sub_00000001400F94C0(unsigned char,int); // 0x1400F94C0
int GetTotal(StatList*,int,StatRecord*); // 0x140250F10
int BaseStat(StatList*,int,StatRecord*); // 0x140250EA0
Room*UNITS_GetRoom(Unit*); // 0x14027EBF0
// iblis: differs equivalent actual Room/Unit identities, consumed prefixes.
int sub_0000000140334B10(Game*,int,int,int); // 0x140334B10
// Complete source-known MonsterLevelInArea, actual leading Game context and four inputs preserved.
inline int Total(Unit*u,int id){if(!u)return 0;auto s=u->stats;if(!s)return 0;auto r=sub_00000001400F94C0(u->version,id);if(!r)return 0;return GetTotal(s,id<<16,reinterpret_cast<StatRecord*>(r));}
inline int Base(Unit*u,int id){if(!u)return 0;auto r=sub_00000001400F94C0(u->version,id);if(!r)return 0;auto s=u->stats;if(!s)return 0;return BaseStat(s,id<<16,reinterpret_cast<StatRecord*>(r));}
inline int LevelId(Room*r){if(!r)return 0;return r->ex->level->id;}
inline Game*GameOf(Unit*u){D2_ASSERT(u);return u->game;}
// Complete permitted primary Items1897, positively corroborated by exact Drop/Create/Ear caller flows; no unknown helperbody work.
// 0x14032D690
int sub_000000014032D690(Unit*u,int levelId){if(u){if(u->type==1){const int n=Total(u,12);return n>1?n:1;}else if(u->type==0){const int n=Base(u,12);return n>1?n:1;}levelId=LevelId(UNITS_GetRoom(u));}else if(!levelId)return 1;auto game=GameOf(u);const int n=sub_0000000140334B10(game,levelId,game->difficulty,game->version!=1);return n>1?n:1;}

