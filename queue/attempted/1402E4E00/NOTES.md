
## 2r-lanes0406-esk (esk), 2026-12-24 04:41:47Z

# Gold splitting: complete source negative

Whole primary Items.cpp3542..3602 and Units.cpp846, actual Game mode/format/version, canonical nine-slot FreeCoordinates, opaque three-slot CreateItem and six-slot DropItem all corroborated. Modern output capacity is fixed32, gold pile max2000000000, placement size1 or3. All six original target formals retained; unused original maxCount is labelled specialization, no slot invented or omitted.

Claim terminal0 then separately inspected JSON ownership before source edits. Prior aggregate1 is only UNTRIED2r-l34k (no time for C8 descriptor/open callees), no previous compiled source.

Full supported C8 descriptor: primary D2ItemsWorld.h90..118 proves DWORD flags2. Initial borrowed32D130 view incorrectly widened it toU64; corrected current source toDWORD plus natural final4-byte padding, sizeofC8 unchanged. Baseline912raw/891normalized; corrected911raw/890normalized vs918. Both complete source bodies preserve all3 actual asserts. Broad frame190/native188 and NV, Game.mode scheduling, local C8 memset vsnative scalar/SIMD initialization, and SetGold setup differences remain. No EQUAL, no semantic/equivalence claim, no raw/alignment/flags/RA grammar.

The canonical known APIs stay opaque: CreateItem32B9C0, FreeCoords2ACDB0, DropItem330740. No downstream body inspection or protection/network work. Primary output array writes are count<32 and successful item creation only. Whole unsigned amount arithmetic and original pile split preserved.

Full preferred source follows for portable archive.

```cpp
#include "D2Assert.h"
extern "C" void* memset(void*,int,unsigned long long);
#pragma intrinsic(memset)
struct Room;struct Seed;struct Table_140761FF0;
struct Coord{int x,y;};
struct ItemData{char p0[0x18];unsigned flags;};
struct StaticPath{char p0[0x10];Coord position;};
struct DynamicPath{unsigned short xFraction,x,yFraction,y;};
struct Unit{int type;char p4[0xC];ItemData*item;char p18[0x20];union{StaticPath*stat;DynamicPath*dynamic;};};
struct Game{char p0[0x106];unsigned char version;char p107[0x1D];int mode;unsigned short format;};
struct ItemRow{char bytes[448];};
struct Tables{char p0[0x258];const Table_140761FF0*codes;char p260[0x1360];ItemRow*items;};
struct D2DataTablesSlotStrc{Tables*tables;void*unused;};
extern D2DataTablesSlotStrc g_aDataTables[4]; // 0x0000000141D259C0
int sub_0000000140761FF0(const Table_140761FF0*,unsigned); // 0x0000000140761FF0
Room*UNITS_GetRoom(Unit*); // 0x0000000140237CA0
Room*COLLISION_GetRoomBySubTileCoordinates(Room*,int,int); // 0x0000000140255D60
// iblis: differs equivalent actual Room alias; complete known three-input room lookup unchanged.
Room*COLLISION_GetFreeCoordinatesImpl(Room*,Coord*,Coord*,int,unsigned,unsigned,int,int,int); // 0x0000000140265040
// iblis: differs equivalent actual Coord/Room aliases; all nine source inputs retained.
void sub_00000001402E7500(Game*,Unit*,Unit*,Room*,int,int); // 0x00000001402E7500
// iblis: differs equivalent known Game/Unit/Room aliases, opaque DropItem six-input API unchanged.
int sub_000000014023CC10(Unit*); // 0x000000014023CC10
void STATLIST_SetUnitStat(Unit*,int,int,unsigned short); // 0x000000014020E5D0
struct DropTail{unsigned char earLevel;int quantityOverride;char name[61];int prefix[3],suffix[3];DropTail(){memset(this,0,sizeof(*this));}};
struct Drop{Unit*unit;Seed*seed;Game*game;int level,unused1C,id,spawn,x,y;Room*room;unsigned short init,format;int force,quality,quantity,minDur,maxDur,itemIndex;unsigned flags1,seedValue,itemSeed;DropTail tail;unsigned flags2;};
static_assert(sizeof(Drop)==0xC8,"full supported modern item-drop record");
Unit*sub_00000001402E2660(Game*,Drop*,int); // 0x00000001402E2660
// iblis: differs equivalent full supported C8 Drop view from source-identified CreateItemUnit; actual CreateItem remains opaque.
inline Tables*GetTables(unsigned char version){D2_ASSERT((unsigned char)(version-1)<=2);return g_aDataTables[version].tables;}
inline ItemRow*ItemFromCode(Game*game,int*id){auto tables=GetTables(game->version);*id=sub_0000000140761FF0(tables->codes,0x20646C67);auto row=*id>=0?tables->items+*id:nullptr;D2_ASSERT(row);return row;}
inline void GetCoords(Unit*unit,Coord*point){D2_ASSERT(unit);switch(unit->type){case 2:case 4:case 5:*point=unit->stat->position;break;default:if(unit->dynamic){point->x=unit->dynamic->x;point->y=unit->dynamic->y;}else{point->x=0;point->y=0;}break;}}
inline Unit*CreateGold(Unit*unit,int id,Game*game){Drop drop={};drop.format=game->format;drop.seed=nullptr;drop.spawn=4;drop.x=0;drop.y=0;drop.room=nullptr;drop.quality=2;drop.flags2|=10u;drop.id=id;drop.unit=unit;drop.game=game;drop.init=1;drop.level=1;Unit*item=sub_00000001402E2660(game,&drop,0);if(item&&item->type==4&&item->item)item->item->flags|=0x10;return item;}
inline void SetGold(Unit*item,int amount){if(amount<0||(item->type==0&&amount>sub_000000014023CC10(item)))amount=0;STATLIST_SetUnitStat(item,14,amount,0);}
// Full primary Items.cpp3542..3602, D2ItemsWorld.h90..118 DWORD flags2, and Units.cpp846 coordinates. Known modern local deltas:
// this entry fixes capacity32, pile limit2000000000 and placement size1/3 by Game.mode.
// All six primary formals remain; actual sixth capacity is specialized to32, never read.
// Item creation expands the complete supported C8 source descriptor, without opaque callee-body work.
// 0x00000001402E4E00
void ITEMS_DropGoldPiles(Game*game,Unit*unit,unsigned amount,Unit**gold,int*count,int maxCount){
 *count=0;int id;if(!ItemFromCode(game,&id))return;
 Room*room=UNITS_GetRoom(unit);unsigned dropped=0;const unsigned total=amount;
 while(dropped<total){if(*count>=32)return;const unsigned pile=amount>2000000000u?2000000000u:amount;dropped+=pile;amount-=pile;
  Coord point;GetCoords(unit,&point);const int x=point.x+2,y=point.y+3;const int size=game->mode?3:1;Coord spawn;
  if(COLLISION_GetRoomBySubTileCoordinates(room,x,y)){spawn.x=x;spawn.y=y;}else spawn=point;
  room=COLLISION_GetFreeCoordinatesImpl(room,&spawn,&point,size,0x3E01,0x801,0,50,1);if(!room)return;
  Unit*item=CreateGold(unit,id,game);if(item){SetGold(item,pile);sub_00000001402E7500(game,unit,item,room,spawn.x,spawn.y);gold[*count]=item;++*count;}
 }
}


```
