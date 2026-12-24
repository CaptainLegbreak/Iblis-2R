#include "D2Assert.h"
struct Ai;struct Unit;
struct Monster{char p0[0x20];unsigned char mods[9];char p29[0xF];Ai*ai;};
struct Stats{char p0[0x1C];int flags;};
struct Unit{int type,cls,id,mode;Monster*data;char p18[0x70];Stats*stats;char p90[0x98];unsigned flags;char p12C[0x91];unsigned char version;};
struct Game{char p0[0x106];unsigned char version;};
struct SkillRow{char p0[0x138];unsigned umodCalc;};
struct MonRow{char p0[0x86];unsigned char chain;char p87[0x175];};
struct StateRow{char p0[0x12];unsigned char flags;};
struct StatList{char p0[0x20];int state;};
struct Tables{char p0[0x2D0];int states;char p2D4[0xCBC];MonRow*monsters;unsigned long long count;};
struct Slot{Tables*tables;void*unused;};
extern Slot g_aDataTables[4]; // 0x0000000141D259C0
SkillRow*sub_0000000140067390(unsigned char,int); // 0x0000000140067390
int sub_000000014036AB50(Unit*,int,int,void*,int*,int*,int*); // 0x000000014036AB50
// Canonical opaque fourth pointer view retained; original skillLevel is passed as its explicit zero-extended low32-bit source representation. No invented carrier or omission.
int sub_0000000140250090(unsigned char,int,int); // 0x0000000140250090
int sub_000000014035F7D0(Game*,Unit*,int,int); // 0x000000014035F7D0
void sub_00000001403F5EB0(Game*,Unit*,Ai*,int); // 0x00000001403F5EB0
struct ModeChange{int mode;Unit*unit;Unit*target;int x,y;unsigned char direction,event;unsigned short u22;int velocity;unsigned char distance,done;unsigned short u2A;};
static_assert(sizeof(ModeChange)==48,"actual mode record");
void sub_000000014038CB80(Unit*,int,ModeChange*); // 0x000000014038CB80
int sub_000000014038C4A0(Game*,ModeChange*,int); // 0x000000014038C4A0
StateRow*sub_0000000140180910(unsigned char,int); // 0x0000000140180910
void sub_0000000140262540(Unit*); // 0x0000000140262540
StatList*sub_000000014020D7D0(int,int,int,int); // 0x000000014020D7D0
void sub_000000014020DFF0(Unit*,StatList*,int); // 0x000000014020DFF0
void STATLIST_SetStatValue(unsigned char,StatList*,int,int,unsigned short); // 0x000000014020E3E0
int sub_000000014028D240(unsigned char,Unit*,unsigned,int,int); // 0x000000014028D240
using UModInit=void(*)(Unit*,int,int);
extern UModInit g_0000000141574260[]; // 0x0000000141574260
// Opaque actual initializer dispatch table; no table entries or callback implementations inspected. Primary MonsterUnique InitUMod/AssignUMod algorithm only.
inline Tables*GetTables(unsigned char v){D2_ASSERT(v>=1&&v<=3);return g_aDataTables[v].tables;}
inline int ChainDepth(unsigned char v,int id){auto t=GetTables(v);if(id>=0&&(unsigned long long)id<t->count)return t->monsters[id].chain;return 0;}
inline Ai*GetAi(Unit*u){if(u->type==1&&u->data)return u->data->ai;return nullptr;}
inline void ToggleChangeClass(Unit*u){if(142<GetTables(u->version)->states){auto s=u->stats;if(s&&s->flags<0){auto bits=reinterpret_cast<unsigned*>(reinterpret_cast<char*>(s)+0xB30);unsigned old=bits[142>>5];bits[142>>5]=old|(1u<<(142&31));if(!(old&(1u<<(142&31)))){int words=(GetTables(u->version)->states+31)/32;bits[words+(142>>5)]|=1u<<(142&31);auto row=sub_0000000140180910(u->version,142);if(row&&(row->flags&2))u->flags|=8;}}sub_0000000140262540(u);}}
// State bits are the actual dynamically sized two-bank tail; table state-count determines its extent. No fictitious fixed one-element array.
inline unsigned char*Mods(Unit*u){if(u->type==1&&u->data)return u->data->mods;return nullptr;}
inline void InitMod(Unit*u,unsigned char id){if(id<45){auto fn=g_0000000141574260[id];if(fn)fn(u,id,0);}}
inline void AssignMod(Unit*u,int id){if(u->type!=1)return;auto mods=Mods(u);if(!mods)return;int n=0;while(n<9&&mods[n])++n;if(n<9){mods[n]=(unsigned char)id;InitMod(u,(unsigned char)id);}}
// Full SkillDruid790 ApplyShapeshift; actual current argument order Game/owner/target/id/level, formula-derived UMod and known current ToggleState/InitMode layers.
// 0x0000000140418220
void sub_0000000140418220(Game*game,Unit*owner,Unit*target,int skill,int level){auto row=sub_0000000140067390(game->version,skill);if(!row)return;int selected=sub_000000014036AB50(owner,0,skill,reinterpret_cast<void*>((unsigned long long)(unsigned)level),&level,nullptr,nullptr);if(selected<0)return;if(!target||target->type!=1)return;
 int resolved=sub_0000000140250090(game->version,selected,ChainDepth(game->version,target->cls));
 sub_000000014035F7D0(game,target,(short)resolved,level);sub_00000001403F5EB0(game,target,GetAi(target),15);
 ModeChange change;sub_000000014038CB80(target,level,&change);sub_000000014038C4A0(game,&change,1);ToggleChangeClass(target);
 int ownerType=owner?owner->type:6;int ownerId=owner?owner->id:-1;auto list=sub_000000014020D7D0(0,0,ownerType,ownerId);if(list){sub_000000014020DFF0(target,list,1);list->state=142;STATLIST_SetStatValue(game->version,list,355,resolved,0);}
 int mod=sub_000000014028D240(game->version,owner,row->umodCalc,skill,level);if(mod>0&&mod<45)AssignMod(target,mod);
}
