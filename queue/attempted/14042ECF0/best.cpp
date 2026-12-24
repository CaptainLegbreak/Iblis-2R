#include "D2Assert.h"
// Full MonsterSpawn.cpp490..636 +MonsterUnique3473/MarkUnique589/InitUMod438. Modern local field and two-input equipment factoring labelled below.
struct Unit;struct StatList{char p0[0x1c];int flags;};
struct MonsterData{char p0[0x1a];unsigned short typeFlags;char p1c[4];unsigned char mods[9];char p29[7];unsigned short flags30;char p32[0x42];int level;};
struct Unit{int type,cls,id,mode;MonsterData*data;char p18[0x70];StatList*stats;char p90[0x94];unsigned flags,flagsEx;char p12c[0x91];unsigned char version;};
struct Region{char p0[0x2d4];int uniqueCount;};
struct Game{char p0[0x106];unsigned char version;char p107[0xc9];Region*regions[1024];};
struct Create{Game*game;void*room,*owner;int id;};
struct MonRecord{char p0[0x32];short base;};
struct StateRecord{char p0[0x12];unsigned char flags;};
struct Tables{char p0[0x2d0];int stateCount;char p2d4[0xf98-0x2d4];unsigned long long monCount;};
struct D2DataTablesSlotStrc{Tables*table;void*other;};
extern D2DataTablesSlotStrc g_aDataTables[4]; // 0x0000000141E14C40
MonRecord*MonStats(unsigned char,int); // 0x000000014006CAE0
int QuestChain(Game*,Unit*,int); // 0x0000000140365E40
void AssignMod(Game*,Unit*,unsigned char,int); // 0x00000001403DCF30
void EquipAncients(Unit*,unsigned short); // 0x000000014042E700
int Alignment(Unit*); // 0x0000000140255080
StateRecord*StateRow(unsigned char,int); // 0x00000001401B75D0
void Refresh(Unit*); // 0x00000001402AA2B0
using InitMod=void(*)(Unit*,unsigned char,int);
// Full source gpfnUModInitFunctions prefix. Only source-known fixed indices6/8/22/31 are used here; no table entries extracted.
extern InitMod g_UModInit[]; // 0x00000001419F2A50
__forceinline Tables*GetTables(unsigned char v){D2_ASSERT(v>=1&&v<=3);return g_aDataTables[v].table;}
__forceinline short Validate(Game*g,int id){if(id<0||id>=(int)GetTables(g->version)->monCount)return-1;return(short)id;}
__forceinline unsigned char*Mods(Unit*u){if(u&&u->type==1&&u->data)return u->data->mods;return nullptr;}
__forceinline int TypeFlag(Unit*u,unsigned short mask){return u&&u->type==1&&u->data&&(u->data->typeFlags&mask);}
__forceinline void SetTypeFlag(Unit*u,unsigned short mask){if(u&&u->type==1&&u->data)u->data->typeFlags|=mask;}
__forceinline int LevelId(Unit*u){if(u->data)return u->data->level;return 0;}
__forceinline void MarkUnique(Game*g,Unit*u){if(u&&u->type==1){if(!u->data||!(u->data->flags30&2)){auto region=g->regions[LevelId(u)];if(region&&!TypeFlag(u,8)&&Alignment(u)!=2)++region->uniqueCount;}SetTypeFlag(u,8);}}
__forceinline int CountMods(unsigned char*p){int i=0;while(i<9&&p[i])++i;return i;}
__forceinline void InlineAssign(Game*g,Unit*u,unsigned char mod,int unique){if(!u||u->type!=1)return;auto p=Mods(u);if(!p)return;if(unique)MarkUnique(g,u);int i=CountMods(p);if(i<9){p[i]=mod;auto init=g_UModInit[mod];if(init)init(u,mod,unique);}}
__forceinline void Flag(Unit*u,unsigned mask){if(u)u->flags|=mask;}
__forceinline unsigned*Bits(StatList*s){return reinterpret_cast<unsigned*>(reinterpret_cast<unsigned char*>(s)+0xb30);}
__forceinline void EnableState(Unit*u,int id){D2_ASSERT(u);if(id<GetTables(u->version)->stateCount){auto s=u->stats;if(s&&s->flags<0){unsigned long long index=(unsigned long long)id>>5;unsigned mask=1u<<(id&31);unsigned old=Bits(s)[index];Bits(s)[index]=old|mask;if(!(old&mask)){auto v=u->version;unsigned long long offset=(GetTables(v)->stateCount+31)/32;Bits(s)[index+offset]|=mask;auto row=StateRow(v,id);if(row&&(row->flags&2))u->flagsEx|=8;}}Refresh(u);}}
// 0x000000014042ECF0
void MONSTERSPAWN_SetupBossMods(Create*create,Unit*u){Game*g=create->game;int id=create->id;auto row=MonStats(g->version,id);int raw=row?row->base:id;short base=Validate(g,raw);switch(base){
case 0xd3:if(create->id!=0x2c4){QuestChain(g,u,13);QuestChain(g,u,9);return;}AssignMod(g,u,6,1);AssignMod(g,u,18,1);return;
case 0xaf:// Full QUESTS_WarrivSpawn1220 has only Jerhyn201/Guard331 cases; source constantWarriv175 reaches neither. Only datasetassert remains observable.
(void)GetTables(g->version);return;
case 0xfa:QuestChain(g,u,12);Flag(u,0x800);if(u&&u->type==1&&u->data)u->data->flags30|=1;return;
case 0xf3:if(create->id!=0x2c1){InlineAssign(g,u,22,1);QuestChain(g,u,23);return;}InlineAssign(g,u,22,1);InlineAssign(g,u,8,1);InlineAssign(g,u,6,1);return;
case 0x16e:QuestChain(g,u,19);Flag(u,0x20000);AssignMod(g,u,22,1);return;
case 0x154:case 0x155:case 0x156:case 0x157:Flag(u,0x20000);return;
case 0xf2:if(create->id!=0x2c0){QuestChain(g,u,20);AssignMod(g,u,22,1);return;}AssignMod(g,u,22,1);AssignMod(g,u,30,1);AssignMod(g,u,17,1);AssignMod(g,u,8,1);AssignMod(g,u,6,1);return;
case 0x9c:if(create->id!=0x2c3){AssignMod(g,u,22,1);QuestChain(g,u,6);return;}AssignMod(g,u,23,1);AssignMod(g,u,6,1);AssignMod(g,u,29,1);return;
case 0x199:QuestChain(g,u,24);return;
case 0x100:if(create->id!=0x2c2){AssignMod(g,u,22,1);QuestChain(g,u,22);return;}AssignMod(g,u,6,1);AssignMod(g,u,18,1);return;
case 0x197:QuestChain(g,u,17);return;
case 0xe5:QuestChain(g,u,8);return;
case 0x10b:AssignMod(g,u,12,1);AssignMod(g,u,22,1);QuestChain(g,u,2);EnableState(u,118);return;
case 0x11c:AssignMod(g,u,23,1);AssignMod(g,u,22,1);return;
case 0x124:InlineAssign(g,u,31,0);return;
case 0x192:AssignMod(g,u,22,1);return;
case 0x1b2:QuestChain(g,u,32);return;
case 0x20e:QuestChain(g,u,34);AssignMod(g,u,22,1);return;
case 0x21c:case 0x2e9:EquipAncients(u,(unsigned short)base);return;
case 0x220:if(create->id!=0x2c5){QuestChain(g,u,36);AssignMod(g,u,22,1);return;}AssignMod(g,u,22,1);AssignMod(g,u,18,1);AssignMod(g,u,8,1);AssignMod(g,u,6,1);return;
default:return;
}}
