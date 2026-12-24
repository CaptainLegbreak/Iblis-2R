
## 2r-8hy5 (claude), 2026-12-22 18:27:32Z

# 1403D49D0 not matched (332 vs 341)

Spawns a monster through 0x14042FF30 (SpawnArgs_140430680 as in 0x140430750: flags | 0x140, value -1); when x and y
are both 0 it first asks 0x14035FAB0 for a spot (&x, &y, mode), returning null if none; without an owner a failed
spawn is retried with value 5; the result is registered with 0x1403D4440. Logic in work/1403D49D0/candidate.cpp
(x/y copied into locals, which gives the original's early register loads).

Left: the original spills the owner (r8) to its home slot at entry and reloads it after 0x14035FAB0, keeping x, y,
id, game and room in r14/rdi/rbx/r12/r13, and only saves rsi/r15 after the early return (shrink-wrapped). Ours keeps
the owner in rbx and saves differently. Tried: owner as a by-value struct, taking its address via memcpy.

## 2r-lanes0406-esk (esk), 2026-12-24 03:37:55Z

# 1403D49D0: one genuine complete type/hierarchy probe, negative

Read full prior six-compile other-owner history (332/native341); no own previous attempt. Their baseline anonymous request invented ushort/uint fields in natural gap and manually copied owner pointer; byvalue/memcpy address forms exhausted. No repeat of those families.

New source mechanism is independently exact natural64 SpawnArgs_140430680 with untouched six-byte alignment gap and actual extra=nullptr DMI, plus COMPLETE primary MonsterSpawn.cpp296 SpawnMonster and356 SpawnInCoordList construction helpers. Full role source MonsterUnique.cpp2019..2084, current eight inputs independently proven by whole source-correlated3DBBA0 and current341. Modern normal-GUID specialization consumes classic fixed-1 branch; inherited WORD flags additional input retained. All eight actual inputs used as source requires. No invented carriers, qualifiers, alias promises, artificial fields or omitted used slots.

Only opaque known ordinary FindSpawn35FAB0 actual7, Spawn42FF30 actual1, Register3D4440 actual2; no protected/network/loader body. No new safety assumptions, all source output coordinates are written before successful use by full FindSpawn source.

ONE complete substantive scratch compile364/native341. Natural constructor/source helper hypothesis falsified; old home-slot/shrinkwrap/GPR phase not solved. No EQUAL/submission/equivalence filing. No further type/loop/register grammar warranted. Preferred complete valid new source follows; old metric332 remains historical next-agent artifact, not adoption of anonymous gaps.
struct D2GameStrc;struct D2ActiveRoomStrc;struct D2RoomCoordListStrc;struct D2UnitStrc;
struct SpawnArgs_140430680{D2GameStrc*game;D2ActiveRoomStrc*room;D2RoomCoordListStrc*area;int id,mode,guid,x,y,search;unsigned short flags;void*extra=nullptr;};
static_assert(sizeof(SpawnArgs_140430680)==64,"actual natural64 request; six alignment bytes untouched");
void*Spawn(SpawnArgs_140430680*); // 0x000000014042FF30
int sub_000000014035FAB0(D2GameStrc*,D2ActiveRoomStrc*,D2RoomCoordListStrc*,int,int*,int*,int); // 0x000000014035FAB0
void sub_00000001403D4440(D2GameStrc*,D2UnitStrc*); // 0x00000001403D4440
__forceinline D2UnitStrc*SpawnMonster(D2GameStrc*g,D2ActiveRoomStrc*r,int x,int y,int id,int mode,int search,unsigned short flags){SpawnArgs_140430680 args;args.guid=0;args.id=id;args.mode=mode;args.room=r;args.search=search;args.game=g;args.area=nullptr;args.flags=flags;args.x=x;args.y=y;return static_cast<D2UnitStrc*>(Spawn(&args));}
__forceinline D2UnitStrc*SpawnInCoordList(D2GameStrc*g,D2ActiveRoomStrc*r,D2RoomCoordListStrc*area,int x,int y,int id,int mode,int search,unsigned short flags){SpawnArgs_140430680 args;args.guid=0;args.id=id;args.mode=mode;args.room=r;args.search=search;args.game=g;args.area=area;args.flags=flags;args.x=x;args.y=y;return static_cast<D2UnitStrc*>(Spawn(&args));}
// Complete primary MonsterUnique.cpp2019..2084 normal-GUID branch and MonsterSpawn.cpp296/356 constructors.
// Modern eight-input specialization fixes classic nUnitGUID=-1 and adds inherited WORD flags, as independently proved in full current3DBBA0 caller and this complete source-correlated body.
// Real natural64 request/DMI comes from exact360420/430680. No invented gap fields, memcpy carrier, extra stores or false alias claims.
// 0x00000001403D49D0
D2UnitStrc*sub_00000001403D49D0(D2GameStrc*game,D2ActiveRoomStrc*room,D2RoomCoordListStrc*area,int x,int y,int classId,int avoidWarps,unsigned short inheritedFlags){
 if(!x&&!y){if(!sub_000000014035FAB0(game,room,area,classId,&x,&y,avoidWarps))return nullptr;}
 D2UnitStrc*monster=nullptr;
 const unsigned short flags=inheritedFlags|0x140;
 if(area)monster=SpawnInCoordList(game,room,area,x,y,classId,1,-1,flags);
 else{monster=SpawnMonster(game,room,x,y,classId,1,-1,flags);if(!monster)monster=SpawnMonster(game,room,x,y,classId,1,5,flags);}
 if(!monster)return nullptr;
 sub_00000001403D4440(game,monster);return monster;
}
