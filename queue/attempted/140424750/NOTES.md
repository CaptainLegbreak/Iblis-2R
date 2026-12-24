
## 2r-lanes0406-esk (esk), 2026-12-24 04:31:23Z

# 140424750 SpawnCainTown, source-complete negative0406
Full primary a1q4.cpp823..923, MonsterSpawn296 constructor, Dungeon303 full32B coords getter and D2Drlg.h54 eight-int layout read. Four parent inputs retained; bounded initial21-step adjustment and20 retries plusfinal spawn retained, historical x=originalY fallback preserved. Modern embedded quest field projections71/72/8C/next310 source-correlated by whole routine; no full extra class/constructor claim. Full natural64 SpawnArgs/extra nullptr DMI independently exact360420/430680, alignment gap untouched.

Prior1 ONLY UNTRIED sketch 'three SpawnArgs/unwind offsets'; no source tries/reviewer denial. New real types/fullhelper hierarchy normalcompiled without ANY unwind error or tool/image/flag workaround.

THREE full source bodies: initial incomplete6-slot FreePosition gave728raw/722normalized/native754. IMPORTANT CORRECTION before further adoption: complete primaryQuests1803 has seven slots and modern added Game => EIGHT SOURCE slots. Owner-reviewed stock dropped[0,6,7] explicitly covers Game and both trailing slots, body overwrites those homes before anyread. Previous six-slot matched declarations and ownoldcached6 view omitted source formals; NOT adopted as complete ABI. Corrected preferred caller retains Game and original id1/2,radius100. No declaration/protection/callee rework. Full source GetFreePosition writes out room on BOTH success and final failure; no guessednonnull/initialized invariant.

Correct8 source raw760/native754; stock6setup removal722. Stock compiled-without2droppedstackargs728/722, normal approved table unchanged. Final whole SpawnMonster ordinary external source declaration vsforceinline INERT same760/722. No noinline attribute, fakeextraformal, unused carrier, padding, qualifier, branchforcing or other grammar variants.

Broad native frame120 vsours80 (three requests versus source stack reuse), saved-register/home choices and placementcounter/coordinate phases. Not solely argument setups or byte-size difference. All3 routine roles opaque unchanged: SpawnNormal1, collision room3, FreePosition8. No protected/network/loader implementation. No EQUAL, submission or equivalence filing; no further probes justified. Initial incomplete-six file is diagnostic only; preferred candidate includes all8 slots and full portable source follows.
#include "D2Assert.h"
extern "C" void*__cdecl memcpy(void*,const void*,unsigned long long);
extern "C" void*__cdecl memset(void*,int,unsigned long long);
#pragma intrinsic(memcpy)
#pragma intrinsic(memset)
struct Point{int x,y;};
struct RoomCoords{int x,y,width,height,tileX,tileY,tileWidth,tileHeight;};
static_assert(sizeof(RoomCoords)==32,"full primary D2DrlgCoords8int layout");
struct D2ActiveRoomStrc{char p0[0x80];RoomCoords coords;};
struct D2UnitStrc{int type,cls,id,mode;char p10[0x114];unsigned flags;};
// Non-original partial current quest record: only whole-primary-correlated fields are named; no full extra class/constructor claim.
struct Quest{int id;char p4[0x6D];unsigned char spawned,pending;char p73[0x19];int cainGuid;char p90[0x280];Quest*next;};
struct Control{Quest*first;};
struct D2GameStrc{char p0[0x21D8];Control*control;};
struct CoordList;
struct SpawnArgs_140430680{D2GameStrc*game;D2ActiveRoomStrc*room;CoordList*area;int id,mode,guid,x,y,search;unsigned short flags;void*extra=nullptr;};
static_assert(sizeof(SpawnArgs_140430680)==64,"exact natural64 request; alignment gap untouched");
void*Spawn(SpawnArgs_140430680*); // 0x000000014042FF30
void sub_000000014036AF70(D2GameStrc*,D2ActiveRoomStrc*,Point*,int,int,D2ActiveRoomStrc**,int,int); // 0x000000014036AF70
D2ActiveRoomStrc*COLLISION_GetRoomBySubTileCoordinates(D2ActiveRoomStrc*,int,int); // 0x000000014029DA80
__forceinline Quest*GetQuest(D2GameStrc*game,int id){if(!game->control)return nullptr;for(auto q=game->control->first;q;q=q->next)if(q->id==id)return q;return nullptr;}
// Complete primary Dungeon303 and actual32B type: both full-copy and null-zero branches, destination assertion retained (local destination always nonnull).
__forceinline void GetRoomCoords(D2ActiveRoomStrc*room,RoomCoords*out){D2_ASSERT(out);if(!room){memset(out,0,sizeof(RoomCoords));return;}memcpy(out,&room->coords,sizeof(RoomCoords));}
D2UnitStrc*SpawnMonster(D2GameStrc*g,D2ActiveRoomStrc*r,int x,int y,int id,int mode,int rings,unsigned short flags){SpawnArgs_140430680 args;args.guid=0;args.id=id;args.mode=mode;args.room=r;args.search=rings;args.game=g;args.area=nullptr;args.flags=flags;args.x=x;args.y=y;return static_cast<D2UnitStrc*>(Spawn(&args));}
__forceinline void Spawned(Quest*q,D2UnitStrc*unit){unit->flags|=0x3000000;q->spawned=1;q->pending=0;q->cainGuid=unit?unit->id:-1;}
// Full permitted a1q4.cpp823..923 algorithm, all FOUR incoming inputs retained. FreePosition keeps all EIGHT source slots: modern Game plus all seven primaryQuests1803 formals, including unused id and radius100. Owner-reviewed stock dropped[0,6,7] expressly covers these slots; no table/tool changes. Earlier six-slot declarations omitted trailing source formals and are not adopted. No callee body rework or hidden carrier.
// Full MonsterSpawn296 helper now has ordinary external source definition, not forceinline; no noinline attribute, fake clobber or compiler flag.
// Full real natural64 constructor and actual32B RoomCoords replace older untried anonymous SpawnArgs sketch. If stock unwind error recurs, stop; no tool/flag/image workaround.
// 0x0000000140424750
void ACT1Q4_SpawnCainInTown(D2GameStrc*game,D2ActiveRoomStrc*room,int x,int y){
 auto quest=GetQuest(game,4);if(!quest)return;
 D2ActiveRoomStrc*freeRoom=room;RoomCoords bounds;GetRoomCoords(room,&bounds);Point point;point.x=x;point.y=y;
 int counter=0;
 while(point.x<bounds.x||point.y<bounds.y||point.x>=bounds.width+bounds.x-1||point.y>=bounds.height+bounds.y-1){++counter;++point.x;++point.y;if(counter>20){point.x=y;break;}}
 sub_000000014036AF70(game,room,&point,2,0x100,&freeRoom,1,100);
 if(!freeRoom){freeRoom=room;point.x=x;point.y=y;}
 auto cain=SpawnMonster(game,freeRoom,point.x,point.y,265,1,5,0);if(cain){Spawned(quest,cain);return;}
 counter=0;
 do{++point.x;++point.y;freeRoom=COLLISION_GetRoomBySubTileCoordinates(freeRoom,point.x,point.y);if(!freeRoom){freeRoom=room;point.x=x;point.y=y;}
 sub_000000014036AF70(game,freeRoom,&point,2,0x100,&freeRoom,2,100);if(!freeRoom){freeRoom=room;point.x=x;point.y=y;}++counter;
 cain=SpawnMonster(game,freeRoom,point.x,point.y,265,1,10,0);if(cain){Spawned(quest,cain);return;}
 }while(counter<20);
 cain=SpawnMonster(game,room,x,y,265,1,15,0);if(!cain)return;Spawned(quest,cain);
}
