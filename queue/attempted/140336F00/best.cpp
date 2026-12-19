#include "D2Assert.h"
struct Unit;struct Level{char u0[0x1f8];int id;};struct RoomEx{char u0[0x90];Level*level;};struct Room{char u0[0x18];RoomEx*extra;};struct ObjectRegion{char u0[0x1c];short trapId;};struct ObjectControl{char u0[0x68];ObjectRegion*regions[1024];};struct MonsterData{short id;char u2[0x32];};struct MonsterRegion{char u0[0x1c];unsigned char count;char u1d[3];MonsterData data[1];};struct Game{char u0[0x106];unsigned char version;char u107[0xc9];MonsterRegion*monsterRegions[1024];ObjectControl*objects;};struct Context{Game*game;Unit*object;};struct Tables{char u0[0xf98];int count;};struct Slot{Tables*tables;void*other;};
extern Slot g_aDataTables[]; // 0x0000000141E14C40
Room* UNITS_GetRoom(Unit*); // 0x000000014027EBF0
// iblis: differs same actual Unit/Room pointer prefixes as canonicalD2UnitStrc/D2ActiveRoomStrc.
unsigned char Act(unsigned char,int); // 0x00000001402593D0
inline int LevelId(Room*r){if(!r)return 0;return r->extra->level->id;}
inline MonsterRegion* MonsterRegionForLevel(MonsterRegion**regions,int level){return regions[level];}
inline int Count(unsigned char v){D2_ASSERT(v>=1&&v<=3);return g_aDataTables[v].tables->count;}
// Full primary objrgn.cpp973 and actual modern narrow monster-ID arrays/region fields. Unsigned16 result is the live current source ABI (all callers explicitly consume AX).
// 0x140336F00
unsigned short OBJRGN_GetTrapMonsterId(Context*op){int level=LevelId(UNITS_GetRoom(op->object));unsigned char act=Act(op->game->version,level);ObjectRegion*region=op->game->objects->regions[level];if(region->trapId<0||region->trapId>=Count(op->game->version)){short ids1[]={5};short ids2[]={96};short ids3[]={0,170,274,379,383,387};const short*ids=ids1;if(act==1)ids=ids2;MonsterRegion*mon=MonsterRegionForLevel(op->game->monsterRegions,level);region->trapId=234;for(long long j=0;j<mon->count;++j){const int id=mon->data[j].id;for(int i=0;i<1;++i){if(id>=ids[i]&&id<ids[i]+5){region->trapId=ids[i];return ids[i];}}for(int i=0;i<6;++i){if(id>=ids3[i]&&id<ids3[i]+4){region->trapId=ids3[i];return ids3[i];}}}}return region->trapId;}
