
## 2r-lanes0406-esk (esk), 2026-12-24 03:32:44Z

# 1403DBBA0 source-complete bounded negative, 0406

Full permitted primary MonsterUnique.cpp3589..3781 and inline helpers read. Role independently proven by complete source-correlated caller360920 and SIX actual inputs: Game,Room,X,Y,superId,inherited WORD flags. No prior history/work tries before grant.

All six inputs retained; ordinary offline gameplay. Quest/AI/spawn/UMod APIs opaque, no protected/network/loader body. Modern local spawnState18F64 branch, five retries, byte modifier columns and per-level quest gating are labelled current-source adaptations. Natural64B SpawnArgs is independently exact360420/430680.

Safety: exact matched MonUMod loader2B3DB0 explicitly caps loaded table size to256, proving actual modCount memset of bool used[256] bounded. No invented count assumption or reduced initialization. Nine modifier slots: scan checks n>=5 before at most3 fixed+2 difficulty additions. All actual GetTables/state retail assertions retained.

Four launches: missing SDK string.h error, then THREE complete bodies. Process-only CL /I pinned ucrt+shared restores unchanged headers.
1. Initial raw2561, normalized2505/native2497. REJECT first-full2505.cpp group API: 3D4B30 is actual extracted SpawnMinionGroup SEVEN slots (Game,Room,CoordList,Unit,min,max,flags), not old wrapper eight. Source wrapper bSpawnMinions=1 is consumed by unconditional group call; separate actual7330/7400 calls implement remaining initialization.
2. Correct7 group API, primary pointer-increment ModCount, INT aura and literal autopos block. Raw2557. Stock after8 drops reports outside-image relocation due preceding block/order difference; not a real target. PREFERRED faithful source/current tool best. Earlier normalized total2513, native2497.
3. Honest C++32B map constructor/destructor lifetime, actual four field initializations +opaque Member cleanup, raw2573/normalized2513. Inert/worse. No fake clobbers/qualifiers/alias claims or helper parity.

Remaining broad frame1C8/native1B8, X/Y/superId registers, scan roles, spawn-request store order and argument phase. Full switch exists beyond initial source symbol-disassembly boundary; truncated LCS is not missing tail. No EQUAL, submission or equivalence filing; no further grammar variants justified.

Preferred complete valid source follows, portable if metric artifacts change:
#include "D2Assert.h"
#include <string.h>
#include <stddef.h>
struct Game;struct Room;struct CoordList;struct Unit;
struct Seed{unsigned low,high;};
struct Ai{char p0[0x38];unsigned short flags;char p3A[0x26];Game*game;int owner,type;};
struct Monster{char p0[0x1A];unsigned short flags;char p1C[4];unsigned char mods[9];char p29;short boss;char p2C[0xC];Ai*ai;};
struct StatList{char p0[0x1C];int flags;char p20[0xB1C];unsigned stateBits[1];};
struct Unit{int type,cls,id,mode;Monster*data;char p18[0x10];Seed seed;char p30[0x58];StatList*stats;char p90[0x98];unsigned flagsEx;char p12C[0x91];unsigned char version;};
struct Level{char p0[0x1F8];int id;};
struct RoomEx{char p0[0x90];Level*level;};
struct Room{char p0[0x18];RoomEx*roomEx;};
struct Game{char p0[0x104];unsigned char difficulty,p105,version;char p107[0x5561];unsigned char bosses[0x138FC];int spawnState;};
static_assert(offsetof(Game,spawnState)==0x18F64,"actual local game spawn state");
struct Record_1402B49F0{char p0[8];int cls,hc;unsigned char mods[3];char p13[5];int minGroup,maxGroup;unsigned char autopos,stacks;char rest[0x12];};
static_assert(sizeof(Record_1402B49F0)==0x34,"actual SuperUnique row");
struct Record_1401B75D0{char p0[0x12];unsigned char flags;};
struct Tables{char p0[0x2D0];unsigned long long stateCount;char p2D8[0xDD8];Record_1402B49F0*superRows;unsigned long long superCount;char p10C0[0x3B0];int modCount;};
struct D2DataTablesSlotStrc{Tables*tables;void*unused;};
extern D2DataTablesSlotStrc g_aDataTables[4]; // 0x0000000141E14C40
extern const unsigned gdwBitMasks[32]; // 0x000000014165ABB0
struct HashSet{unsigned long long buckets;void*data;unsigned long long count;float maxLoad;};
struct SpawnArgs_140430680{Game*game;Room*room;CoordList*area;int id,mode,guid,x,y,search;unsigned short flags;void*extra=nullptr;};
Record_1402B49F0*sub_00000001402B49F0(unsigned char,int); // 0x00000001402B49F0
Record_1401B75D0*sub_00000001401B75D0(unsigned char,int); // 0x00000001401B75D0
void*Spawn(SpawnArgs_140430680*); // 0x000000014042FF30
Unit*sub_00000001403D49D0(Game*,Room*,CoordList*,int,int,int,int,short); // 0x00000001403D49D0
void sub_00000001403D3890(Game*,Unit*,HashSet*); // 0x00000001403D3890
unsigned char sub_00000001403D3CF0(Game*,Unit*,const bool*,const HashSet*,bool*); // 0x00000001403D3CF0
void Member_140079D20(HashSet*); // 0x0000000140085E30
void sub_00000001403D4B30(Game*,Room*,CoordList*,Unit*,int,int,short); // 0x00000001403D4B30
void sub_00000001403D7330(Unit*); // 0x00000001403D7330
void sub_00000001403D7400(Unit*); // 0x00000001403D7400
void sub_00000001403D5BE0(Unit*,unsigned char,int); // 0x00000001403D5BE0
void sub_0000000140365E40(Game*,Unit*,int); // 0x0000000140365E40
void sub_0000000140441530(Game*,Unit*,Ai*,int); // 0x0000000140441530
void QUESTS_MonsterSpawn(Game*,Unit*); // 0x000000014043E3A0
Room*UNITS_GetRoom(Unit*); // 0x000000014027EBF0
void*sub_0000000140430680(Game*,Unit*,int,int,int,short); // 0x0000000140430680
int sub_00000001404308F0(Game*,Unit*,int,int,int,int,short); // 0x00000001404308F0
short sub_00000001402991F0(unsigned char,Room*,int); // 0x00000001402991F0
void sub_00000001403DCF30(Game*,Unit*,unsigned char,int); // 0x00000001403DCF30
void sub_00000001402AA2B0(Unit*); // 0x00000001402AA2B0
__forceinline Tables*GetTables(unsigned char v){D2_ASSERT(v>=1&&v<=3);return g_aDataTables[v].tables;}
__forceinline Monster*Data(Unit*u){if(u&&u->type==1)return u->data;return nullptr;}
__forceinline unsigned char*UMods(Unit*u){auto d=Data(u);return d?d->mods:nullptr;}
__forceinline void SetFlag(Unit*u,unsigned short f){auto d=Data(u);if(d)d->flags|=f;}
__forceinline void SetBoss(Unit*u,int n){auto d=Data(u);if(d)d->boss=(short)n;}
__forceinline Ai*Control(Unit*u){if(u->type==1&&u->data)return u->data->ai;return nullptr;}
__forceinline int ModCount(unsigned char*m){for(int i=0;i<9;++i,++m)if(!*m)return i;return 9;}
__forceinline int HcIdx(unsigned char v,int id){auto t=GetTables(v);if(id>=0&&(unsigned long long)id<t->superCount)return t->superRows[id].hc;return -1;}
__forceinline unsigned Roll(Seed*s){unsigned long long n=0x6AC690C5ull*s->low+s->high;s->low=(unsigned)n;s->high=(unsigned)(n>>32);return(unsigned)n;}
__forceinline int Limited(Seed*s,int max){if(max<=0)return 0;unsigned n=max;if(n&(n-1))return Roll(s)%n;return Roll(s)&(n-1);}
__forceinline void ToggleState(Unit*u,int state){if(state>=0&&state<(int)GetTables(u->version)->stateCount){auto list=u->stats;if(list&&list->flags<0){unsigned mask=gdwBitMasks[state&31];unsigned previous=list->stateBits[state>>5]&mask;list->stateBits[state>>5]|=mask;if(!previous){int count=(int)GetTables(u->version)->stateCount;list->stateBits[(state>>5)+(count+31)/32]|=mask;auto rec=sub_00000001401B75D0(u->version,state);if(rec&&(rec->flags&2))u->flagsEx|=8;}}sub_00000001402AA2B0(u);}}
__forceinline int LevelId(Room*r){return r?r->roomEx->level->id:0;}
__forceinline void QuestSpawnBelowAct5(Game*g,Unit*u){if(LevelId(UNITS_GetRoom(u))<108)QUESTS_MonsterSpawn(g,u);}
__forceinline void OwnSelf(Game*g,Unit*u){int id=u?u->id:-1;if((u?u->type:6)!=1)return;auto ai=Control(u);ai->flags&=~2;ai->flags|=1;ai->owner=id;ai->type=1;ai->game=g;}
// SpawnMinions wrapper is expanded into actual seven-input SpawnMinionGroup and two initialization helpers; the source bSpawnMinions=1 is consumed by this unconditional group call.
// Complete primary MonsterUnique.cpp3589..3781, with modern six-input caller proven by full360920.
// Non-original physical layout projections name only observed gameplay fields. Opaque APIs retain all source slots.
// Exact MonUMod loader2B3DB0 caps rows at256, proving used[256] initialization/indices. No assumed input bound.
// 0x00000001403DBBA0
Unit*sub_00000001403DBBA0(Game*g,Room*r,int x,int y,int superId,unsigned short flags){
 if(g->difficulty>=3)return nullptr;
 auto row=sub_00000001402B49F0(g->version,superId);
 if(!row||row->cls<0||(!row->stacks&&(g->bosses[superId>>3]&gdwBitMasks[superId&7])))return nullptr;
 // Modern local spawn-state branch: actual explicit constants, no recovered original field name claimed.
 if(g->spawnState==1){SpawnArgs_140430680 args;args.game=g;args.room=r;args.area=nullptr;args.id=333;args.mode=1;args.guid=0;args.x=x;args.y=y;args.search=10;args.flags=0;auto result=static_cast<Unit*>(Spawn(&args));if(result){g->spawnState=2;return result;}}
 int spawnY,spawnX;if(row->autopos){spawnX=0;spawnY=0;}else{spawnY=y;spawnX=x;}
 Unit*monster=nullptr;for(unsigned long long i=0;i<5;++i){if(monster)break;monster=sub_00000001403D49D0(g,r,nullptr,spawnX,spawnY,(short)row->cls,0,(short)flags);}
 if(!monster)return nullptr;
 auto mods=UMods(monster);if(!mods)return monster;
 g->bosses[superId>>3]|=(unsigned char)gdwBitMasks[superId&7];SetFlag(monster,2);SetBoss(monster,superId);
 bool used[256];memset(used,0,GetTables(g->version)->modCount);int aura=0;
 int n=ModCount(mods);if(n>=5)return monster;mods+=n;
 for(int i=0;i<3;++i){unsigned char mod=row->mods[i];if(!mod)break;if(mod==30)aura=1;if(mod!=24){*mods++=mod;used[mod]=true;}}
 HashSet bonus;bonus.buckets=8;bonus.data=nullptr;bonus.count=0;bonus.maxLoad=1.0f;sub_00000001403D3890(g,monster,&bonus);
 for(int i=0;i<g->difficulty;++i){bool forced=false;unsigned char mod=sub_00000001403D3CF0(g,monster,used,&bonus,&forced);if(!mod)break;*mods++=mod;used[mod]=true;}
 Member_140079D20(&bonus);
 int min=row->minGroup,max=row->maxGroup;if(min&&max){min+=g->difficulty;max+=g->difficulty;}
 sub_00000001403D4B30(g,r,nullptr,monster,min,max,(short)flags);sub_00000001403D7330(monster);sub_00000001403D7400(monster);
 if(aura)sub_00000001403D5BE0(monster,30,1);
 auto ai=Control(monster);
 switch(HcIdx(g->version,superId)){
 case 6:ToggleState(monster,118);sub_0000000140365E40(g,monster,5);sub_0000000140441530(g,monster,ai,13);break;
 case 26:case 27:case 29:sub_0000000140365E40(g,monster,19);QuestSpawnBelowAct5(g,monster);break;
 case 36:case 37:case 38:sub_0000000140365E40(g,monster,23);break;
 case 39:sub_0000000140365E40(g,monster,4);break;
 case 10:{unsigned count=Limited(&monster->seed,5)+2;for(;count;--count)sub_0000000140430680(g,monster,4,1,4,64);sub_0000000140430680(g,monster,276,1,4,64);sub_0000000140430680(g,monster,382,1,4,64);sub_0000000140430680(g,monster,385,1,4,64);sub_0000000140430680(g,monster,389,1,4,64);break;}
 case 42:sub_00000001404308F0(g,monster,453,1,20,20,0);sub_0000000140365E40(g,monster,31);QuestSpawnBelowAct5(g,monster);ToggleState(monster,118);break;
 case 43:case 44:case 45:sub_0000000140365E40(g,monster,35);QuestSpawnBelowAct5(g,monster);break;
 case 60:OwnSelf(g,monster);sub_00000001404308F0(g,monster,sub_00000001402991F0(g->version,UNITS_GetRoom(monster),453),1,10,20,64);sub_0000000140365E40(g,monster,34);break;
 case 62:sub_00000001404308F0(g,monster,381,1,20,10,64);break;
 }
 sub_00000001403DCF30(g,monster,22,1);return monster;
}
