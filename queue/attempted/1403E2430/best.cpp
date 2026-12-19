#include "D2Assert.h"
struct Game;
struct Stats{char gap[0x1C];int flags;char gap20[0xB10];unsigned bits[8];};
struct Unit;
struct Path{char gap[0x70];Unit*target;};
struct Unit{int nType;int classId;int id;int mode;char gap10[0x28];Path*path;char gap40[0x48];Stats*stats;char gap90[0x94];unsigned flags,flagsEx;char gap12C[0x91];unsigned char version;};
struct Bank{char gap[0x2D0];int stateCount;};
struct BankSlot{Bank*bank;void*unknown;};
extern BankSlot g_aDataTables[4]; // 0x0000000141E14C40
// iblis: differs: stateCount-only prefix view of actual data-table slots, not a new global.
// D2GameTypes.h86 full ModeChange fields, Win64 pointer widths/natural alignment.
struct ModeChange{int mode;Unit*unit;Unit*target;int x,y;unsigned char direction,event;unsigned short u22;int velocity;unsigned char distance,done;unsigned short u2a;};
// iblis: differs: complete source-known48B ModeChange view adds target at10 to prior partial SlotState.
void sub_00000001403E5120(Unit*,int,ModeChange*); // 0x00000001403E5120
void sub_00000001403E4760(Unit*,int); // 0x00000001403E4760
void sub_0000000140378760(Game*,Unit*); // 0x0000000140378760
int sub_00000001403E4A40(Game*,ModeChange*,int); // 0x00000001403E4A40
// Known AI event callback role from complete source/table/current caller. No descriptor-body/clobber model.
void sub_00000001404424B0(Game*,Unit*,int,int,int); // 0x00000001404424B0
// Actual state helper type guard/version table validation and extended-stat state mask.
inline int CheckState(Unit*unit,int state){
 if(unit){switch(unit->nType){case 0:case 1:case 3:
 unsigned char version=unit->version;D2_ASSERT(version>=1&&version<=3);
 if(state>=0&&state<g_aDataTables[version].bank->stateCount){
 Stats*stats=unit->stats;
 if(stats&&stats->flags<0)return (stats->bits[state/32]&(1u<<(state%32)))!=0;
 }break;}}
 return 0;
}

inline int IsDead(Unit*u){if(!u)return 1;if(u->flags&0x10000)return 1;switch(u->nType){case 0:return u->mode==0||u->mode==17;case 1:return u->mode==0||u->mode==12;default:return (u->flagsEx&0x4000000)!=0;}}
// Actual nullable PATH target getter precedes self exclusion; unit accessor owns both retail assertions.
inline Path*DynamicPath(Unit*u){D2_ASSERT(u);D2_ASSERT(u->nType!=5);return u->path;}

// non-original: previously validated pointer-bit identity predicate, same actual target load and self exclusion.
inline unsigned long long TargetWord(Path*p,Unit*self){if(!p)return 0;auto word=reinterpret_cast<unsigned long long>(p->target);return word!=reinterpret_cast<unsigned long long>(self)?word:0;}
inline Unit*Target(Game*g,Unit*u){sub_0000000140378760(g,u);return reinterpret_cast<Unit*>(TargetWord(DynamicPath(u),u));}
// MonsterMode.cpp2005/2041, folded callbacks source-anchored by both special records.
// 0x00000001403E2430
void sub_00000001403E2430(Game*g,Unit*u){
 // non-original: low pointer word is zero exactly on the nullable fallback; nonnull arm loads real mode.
 int mode=static_cast<int>(reinterpret_cast<unsigned long long>(u));if(u)mode=u->mode;
 sub_00000001403E4760(u,mode);
 ModeChange change;
 sub_00000001403E5120(u,8,&change);
 change.target=Target(g,u);
 sub_00000001403E4A40(g,&change,1);
 if(!CheckState(u,1)||IsDead(u))sub_00000001404424B0(g,u,0,0,0);
}



