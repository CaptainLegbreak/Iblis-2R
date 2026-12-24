
## 2r-lanes0406-esk (esk), 2026-12-24 03:51:49Z

# 14038F080 OpenTowerChest: full first-body near, NOT EQUAL

Full permitted ObjMode.cpp2291..2344, Items.cpp2005/2026 potion getters and source arrays3835..3841, SUnit1327 game getter, Units846 coords all read. All direct APIs independently known ordinary roles: ObjectRecord29C050, chestTC3EECE0 from exact3E5F00/3EB130, Act2593D0 matched, UnitRoom/ChangeMode, complete source-known Drop7 and Event8. Full source/current body corroborates identity; no protected/network/loader body included. Prior1 aggregate ONLY UNTRIED2r-8osc priority 'trade and stash packets come first'; no prior compile/reviewer denial.

Actual one-input Op. Complete current nine retail assertion sites preserved via full coords, room, game and field-set wrappers plus code checks. Health/Mana use source four-entry globals and byte index with explicit>=4 fallback; no unbounded table access, no static data read. Default health/mana HP4/MP4 constants match source and current flow. All seven Drop inputs remain (unused fifthnull/sixth-1 included), all eight Event inputs remain, three chestTC calls kept. Local uninitialized level is OUTPUT ONLY, passed address to each drop and never read by this target. No invented input guarantee.

Current local modern differences are explicitly labelled: source final targetable flag clear is absent the entire modern target. No conclusion about opaque ChangeMode side effects. Actual source bit/animation/event paths retained.

ONE complete substantive source scratch launch. Stock output:
- raw1050/native927;
- with17 stock dropped setups removed935/native927;
- compiler without2 dropped stack argsraw990;
- final stock combined path: SAME927-byte length,14 bytes differ, first atframe allocation50/native40.
This is NOT EQUAL. Stock applies unchanged approved argument handling; SOURCE retains all canonical inputs. No argument/check/tool modifications.

Readonly equiv refuses17/15 instruction differences on default object, since that default retains source argument setup; no filing. Owned LCS default object also contains those setups. Do not claim independently proven operational equality from the final metric alone. Final stock14-byte mismatch is consistent with stack frame/local and saved-home offsets; no fabricated padding, home writes, address intrinsics, qualifiers or extra calls were tried to force those bytes. No further source mechanism justified.

No EQUAL/submission. Complete valid preferred source follows for portable archive:
#include "D2Assert.h"
struct D2GameStrc;struct D2ItemDropStrc;struct D2UnitStrc;
struct Point{int x,y;};
struct Path{unsigned short fractionX,x,fractionY,y;char p8[8];Point coords;};
struct D2UnitStrc{int type,cls,id,mode;char p10[0x28];Path*path;char p40[0x98];D2GameStrc*game;char pE0[0x38];unsigned dropCode;char p11C[0xA1];unsigned char version;};
struct D2GameStrc{char p0[0x104];unsigned char difficulty,p105,version;char p107[0x69];unsigned frame;};
struct Level{char p0[0x1F8];int id;};
struct RoomEx{char p0[0x90];Level*level;};
struct D2ActiveRoomStrc{char p0[0x18];RoomEx*roomEx;};
struct ObjectRecord{char p0[0x9C];unsigned frame1;char pA0[0x5F];unsigned char mode1;};
struct Op{D2GameStrc*game;D2UnitStrc*object;D2UnitStrc*player;void*control;int index;};
extern const unsigned HealthCodes[4]; // 0x0000000141645C00
extern const unsigned ManaCodes[4]; // 0x0000000141645BF0
ObjectRecord*GetObject(unsigned char,unsigned); // 0x0000000140254330
void*sub_00000001403966E0(Op*,int); // 0x00000001403966E0
D2ActiveRoomStrc*UNITS_GetRoom(D2UnitStrc*); // 0x0000000140237CA0
unsigned char DATATBLS_GetActFromLevel(unsigned char,int); // 0x0000000140212520
D2UnitStrc*sub_00000001402E3B40(D2GameStrc*,D2UnitStrc*,int,int*,D2ItemDropStrc*,int,int); // 0x00000001402E3B40
void UNITS_ChangeAnimMode(D2UnitStrc*,int); // 0x0000000140238380
void Event(D2GameStrc*,D2UnitStrc*,int,unsigned,void*,int,int,int); // 0x00000001402EC000
__forceinline unsigned char Version(D2UnitStrc*u){if(!u)return 0;return u->version;}
__forceinline D2GameStrc*GetGame(D2UnitStrc*u){D2_ASSERT(u);return u->game;}
__forceinline int LevelId(D2ActiveRoomStrc*r){if(r)return r->roomEx->level->id;return 0;}
__forceinline void Coords(D2UnitStrc*u,Point*p){D2_ASSERT(u);switch(u->type){case 2:case 4:case 5:p->x=u->path->coords.x;p->y=u->path->coords.y;break;default:if(u->path){p->x=u->path->x;p->y=u->path->y;}else{p->x=0;p->y=0;}break;}}
__forceinline unsigned HealthCode(D2UnitStrc*u){auto room=UNITS_GetRoom(u);D2_ASSERT(room);unsigned char index=DATATBLS_GetActFromLevel(Version(u),LevelId(room));auto game=GetGame(u);if(game&&game->difficulty>0)index+=2;if(index>=4)return 0x20347068;return HealthCodes[index];}
__forceinline unsigned ManaCode(D2UnitStrc*u){auto room=UNITS_GetRoom(u);D2_ASSERT(room);unsigned char index=DATATBLS_GetActFromLevel(Version(u),LevelId(room));auto game=GetGame(u);if(game&&game->difficulty>0)index+=2;if(index>=4)return 0x2034706D;return ManaCodes[index];}
__forceinline void SetCode(D2UnitStrc*u,unsigned code){D2_ASSERT(u);u->dropCode=code;}
// Complete primary ObjMode.cpp2291..2344, Items.cpp2005/2026 potion getters and four-entry source arrays3835..3841, SUnit1327 game getter, Units846 coords.
// Modern actual inventory: nine retail assertions; all remain. Fixed four-entry globals identified by complete source roles and bounded index; no static data read.
// Source classic final targetable-flag store is absent the complete modern target; no ChangeAnimMode implementation or side effects inferred.
// Both two-input ChestTC calls, all seven DropAtUnit inputs and all eight Event inputs retained, including source unused Drop null/type-1.
// 0x000000014038F080
void OBJMODE_OpenTowerChest(Op*op){if(!op->object||op->object->mode==0){auto row=GetObject(op->game->version,op->index);Point coords;Coords(op->object,&coords);
 sub_00000001403966E0(op,4);sub_00000001403966E0(op,4);sub_00000001403966E0(op,4);
 unsigned code=HealthCode(op->object);D2_ASSERT(code);SetCode(op->object,code);int level;
 sub_00000001402E3B40(op->game,op->object,2,&level,nullptr,-1,1);sub_00000001402E3B40(op->game,op->object,2,&level,nullptr,-1,1);
 code=ManaCode(op->object);D2_ASSERT(code);SetCode(op->object,code);
 sub_00000001402E3B40(op->game,op->object,2,&level,nullptr,-1,1);sub_00000001402E3B40(op->game,op->object,2,&level,nullptr,-1,1);
 if(row->mode1){UNITS_ChangeAnimMode(op->object,1);Event(op->game,op->object,1,(row->frame1>>8)+op->game->frame+1,nullptr,0,0,0);}else UNITS_ChangeAnimMode(op->object,2);
}}
