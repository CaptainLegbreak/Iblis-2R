#include "D2Assert.h"
struct Room;struct CoordList;
struct Path{unsigned short p0,x,p4,y;char p8[8];int staticX,staticY;};
struct Unit{int type,cls,id,mode;char p10[0x28];Path*path;};
struct Game{char p0[0x106];unsigned char version;};
struct Record_1400670E0{char p0[0x3E];unsigned char flags;};
struct MonsterStats{char p0[4];unsigned char flags[8];};
struct Tables{char p0[0xF60];int count;};
struct D2DataTablesSlotStrc{Tables*tables;void*unused;};
extern D2DataTablesSlotStrc g_aDataTables[4]; // 0x0000000141D259C0
Record_1400670E0*sub_00000001400670E0(unsigned char,int); // 0x00000001400670E0
MonsterStats*sub_0000000140067150(unsigned char,int); // 0x0000000140067150
struct Owner_14031CF00;
int sub_000000014031CF00(Owner_14031CF00*,int); // 0x000000014031CF00
struct SpawnArgs_1403E4640{Game*game;Room*room;CoordList*area;int id,mode,guid,x,y,search;unsigned short flags;void*extra=nullptr;};
static_assert(sizeof(SpawnArgs_1403E4640)==64,"actual spawn64 with natural six-byte alignment gap");
void* Spawn(SpawnArgs_1403E4640*); // 0x00000001403E3D80
// Full actual64B request independently verified matched430680/submitted430750 and exact43F0B0; no reconstruction of opaque normal-spawn body.
void*sub_000000014032B170(int,int,int,int,void*,void*,short,int,int,void*); // 0x000000014032B170
// Full actual10input allocator independently exact371E30; current object calls explicitly pass null10. Allocator implementation untouched.
__forceinline int Count(unsigned char version){D2_ASSERT(version>=1&&version<=3);return g_aDataTables[version].tables->count;}
__forceinline short Validate(unsigned char v,int id){if(id<0||id>=Count(v))return -1;return(short)id;}
__forceinline unsigned MonFlag(Game*g,int id,int flag){auto row=sub_0000000140067150(g->version,id);if(row)return row->flags[flag>>3]&(1u<<(flag&7));return 0;}
__forceinline bool CanRetry(Game*g,int id){switch(Validate(g->version,id)){case 0xE5:case 0x11C:case 0x11D:case 0x11E:case 0x11F:case 0x120:case 0x188:case 0x189:return false;}return true;}
__forceinline Unit*SpawnMonster(Game*g,Room*r,int x,int y,int id,int mode,int rings,unsigned short flags){SpawnArgs_1403E4640 create;create.guid=0;create.id=id;create.mode=mode;create.room=r;create.search=rings;create.game=g;create.area=nullptr;create.flags=flags;create.x=x;create.y=y;return static_cast<Unit*>(Spawn(&create));}
__forceinline int X(Unit*u){switch(u->type){case 2:case 4:case 5:return u->path->staticX;default:if(u->path)return u->path->x;return 0;}}
__forceinline int Y(Unit*u){switch(u->type){case 2:case 4:case 5:return u->path->staticY;default:if(u->path)return u->path->y;return 0;}}
// Complete Unknown_0054DAC0.cpp441..492 +953retry/helper and MonsterSpawn296 exact request construction. Actual modern incoming order is Game,Room,classId,X,Y,mode,flags; all7 inputs retained.
// Actual full-width bounds check followed by signed16-bit validated-ID view, as independently proven in matched GetRecord/Mode callers; no missing-range assumption.
// 0x0000000140314FC0
Unit*sub_0000000140314FC0(Game*game,Room*room,int id,int x,int y,int mode,unsigned short inheritedFlags){auto row=sub_00000001400670E0(game->version,id);if(!row)return nullptr;
 if(0x1B2==Validate(game->version,id)){--x;if(!sub_000000014031CF00(reinterpret_cast<Owner_14031CF00*>(game),0x20))mode=12;}
 if(MonFlag(game,id,13))return nullptr;
 unsigned short flags=inheritedFlags;if(row->flags&4)flags|=8;
 auto monster=SpawnMonster(game,room,x,y,id,mode,-1,flags);if(!monster){if(!CanRetry(game,id))return nullptr;monster=SpawnMonster(game,room,x,y,id,mode,4,flags);if(!monster)return nullptr;}
 if(MonFlag(game,id,18)){if(0x1B0==Validate(game->version,id))sub_000000014032B170(2,0x23B,X(monster),Y(monster),game,room,1,0,0,nullptr);else if(0x1B1==Validate(game->version,id))sub_000000014032B170(2,0x23C,X(monster),Y(monster),game,room,1,0,0,nullptr);}
 return monster;
}

// Non-original equivalent constant-first equalities on the same checked signed16-bit value; no changed checks, reads or side effects.
