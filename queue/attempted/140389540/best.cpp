#include "D2Assert.h"
struct Game{char p[0x106];unsigned char version;};struct Skill;struct Skills{char p[0x18];Skill* used;};struct Stats{char p[0x1C];int flags;};struct Unit;struct Path{char p[0x70];Unit* target;};
struct Unit{int type,cls,id,mode;char p10[0x28];Path* path;char p40[0x48];Stats* stats;char p90[0x70];Skills* skills;char p108[0x1C];unsigned flags,flagsEx;char p12C[0x91];unsigned char version;};
struct MonRecord{char p[0x32];short base;char p34[0x1C6];unsigned char specialEnd;};
struct Tables{char p[0x2D0];int stateCount;char p2D4[0xCC4];int monCount;};struct Slot{Tables* data;void* other;};extern Slot g_aDataTables[4]; // 0x0000000141D259C0
// iblis: differs equivalent canonical16B slot and actual state2D0/monsterF98 DWORD counts.
extern unsigned char g_0000000141646368[16]; // 0x0000000141646368
MonRecord* sub_00000001400670E0(unsigned char,int); // 0x00000001400670E0
// iblis: differs equivalent source-local monster row pointer, signedbase32/specialend1FA fields.
void sub_000000014038C1C0(Unit*,int); // 0x000000014038C1C0
// iblis: differs equivalent source-local Unit pointer view; actual matched frame-limit helper.
void sub_00000001403F6E40(Game*,Unit*,int,int,int); // 0x00000001403F6E40
// Source-known AI tick stays opaque; modern caller visibly retains all five physical input slots, finalthree zero. No unused-formal/clobber inference.
void sub_0000000140238380(Unit*,int); // 0x0000000140238380
// iblis: differs equivalent partial Unit pointer view, same canonical mode ABI.
void sub_000000014032EBF0(Unit*,int); // 0x000000014032EBF0
void sub_000000014032D070(Game*,Unit*); // 0x000000014032D070
// iblis: differs equivalent ordinary ValidateTarget two-slot ABI and pointer views.
struct ModeChange{int mode,value;Unit* unit;Unit* target;char p18[0x18];};
void sub_000000014038CB80(Unit*,int,ModeChange*); // 0x000000014038CB80
// iblis: differs equivalent48B actual mode-change capture view; existing canonical initialization helper retained.
int sub_000000014038C4A0(Game*,ModeChange*,int); // 0x000000014038C4A0
inline int Type(Unit*u){return u?u->type:6;}
inline unsigned char Version(Unit*u){return u?u->version:0;}
__forceinline int StateCount(unsigned char v){D2_ASSERT(v>=1&&v<=3);return g_aDataTables[v].data->stateCount;}
__forceinline int MonCount(unsigned char v){D2_ASSERT(v>=1&&v<=3);return g_aDataTables[v].data->monCount;}
__forceinline bool State(Unit*u,int state){switch(Type(u)){case 0:case 1:case 3:if(state>=0&&state<StateCount(Version(u))){auto ex=u->stats;return ex&&ex->flags<0&&(reinterpret_cast<unsigned*>(reinterpret_cast<char*>(ex)+0xB30)[state>>5]&(1u<<(state&31)))!=0;}}return false;}
// Complete primary SUNIT_IsDead type/mode checks, internal truth-value view of the modern other-unit flag (only conditional consumers; no public helper ABI claim).
__forceinline unsigned Dead(Unit*u){if(!u)return 1;if(u->flags&0x10000)return 1;switch(u->type){case 0:return u->mode==0||u->mode==17;case 1:return u->mode==0||u->mode==12;default:return u->flagsEx&0x4000000;}}
__forceinline void ThinkUnlessFrozen(Game*g,Unit*u){if(State(u,1)&&!Dead(u))return;sub_00000001403F6E40(g,u,0,0,0);}
inline int Base(Unit*u){if(u&&u->type==1){const int id=u->cls;auto row=sub_00000001400670E0(u->version,id);return row?row->base:id;}return -1;}
inline short ValidBase(unsigned char v,int id){if(id>=0&&id<MonCount(v))return(short)id;return -1;}
inline Unit* Target(Game*g,Unit*u){sub_000000014032D070(g,u);D2_ASSERT(u);D2_ASSERT(u->type!=5);auto path=u->path;Unit* target=path?path->target:nullptr;if(target==u)return nullptr;return target;}
// Complete primary MonsterMode.cpp1952 HandleEndAnimation, known actual mode initialization and source-defined special base-ID cases.
// 0x0000000140389540
void sub_0000000140389540(Game*g,Unit*u){
 const int mode=u?u->mode:0;const int raw=Base(u);const short base=ValidBase(g->version,raw);auto record=sub_00000001400670E0(g->version,raw);sub_000000014038C1C0(u,mode);
 if(record->specialEnd){
 if(base==110){if(mode==8){ThinkUnlessFrozen(g,u);return;}}
 else if(base==247){if(mode==14){ThinkUnlessFrozen(g,u);return;}}
 else if(base==136){if(mode==10||mode==11){ThinkUnlessFrozen(g,u);return;}}
 else if(base==230||base==231){ThinkUnlessFrozen(g,u);return;}
 else if(base==118){if(mode==2){ThinkUnlessFrozen(g,u);return;}}
 else if(base==403){ThinkUnlessFrozen(g,u);return;}
 }
 if(g_0000000141646368[mode]){sub_0000000140238380(u,1);ThinkUnlessFrozen(g,u);return;}
 if(State(u,54)){sub_000000014032EBF0(u,0);if(Dead(u))return;}
 ModeChange change;sub_000000014038CB80(u,1,&change);change.target=Target(g,u);sub_000000014038C4A0(g,&change,1);
}
