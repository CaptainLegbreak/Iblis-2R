#include "D2Assert.h"
struct StatList{char pad[0x1C];int flags;};
struct Unit{int type,classId,id,mode;char pad10[0x78];StatList*stats;char pad90[0x94];unsigned flags,flagsEx;int castId;char pad130[0x8D];unsigned char version;};
struct SkillsTxt{char pad0[0x28];unsigned char flags;char pad29[0x151];short startSound,castOverlay;};
struct StateRecord{char pad[0x12];unsigned char flags;};
struct Tables{char pad0[0x2D0];int states;char pad2D4[0xF94];int overlays;};struct TableSlot{Tables*data;void*unused;};
extern TableSlot g_aDataTables[4]; // 0x0000000141D259C0
struct Settings_077F30{char pad[0x68];int castCounter;};
// iblis: differs same known ordinary Settings prefix, newly used cast-counter field68 only, not a complete class extent.
extern Settings_077F30*g_0000000141D22448; // 0x0000000141D22448
SkillsTxt*GetSkill(unsigned char,int); // 0x0000000140067390
// iblis: differs actual path-target pointer result role; all one source input retained.
Unit*PathTarget(Unit*); // 0x000000014006C8A0
int FirstX(Unit*); // 0x0000000140236BE0
int FirstY(Unit*); // 0x0000000140236C40
void Target(Unit*,Unit*); // 0x0000000140237D10
void Position(Unit*,unsigned short,unsigned short); // 0x0000000140236B70
// iblis: differs source-known client StartSkill modern five actual positions; originalmode=-1 and level moved as current complete caller establishes, finalflag1 retained.
int Start(Unit*,int,int,int,int); // 0x00000001401821F0
int DoSkill(Unit*,int,int,int,bool); // 0x0000000140182F20
void Toggle(Unit*,int,int); // 0x00000001402554A0
StateRecord*StateRow(unsigned char,int); // 0x0000000140180910
void Refresh(Unit*); // 0x0000000140262540
void Sound(int,void*,void*,void*,bool); // 0x00000001400F0180
void*Overlay(Unit*,int,int,int,int,int,int); // 0x00000001400CAD10
inline unsigned char Version(Unit*u){if(!u)return 0;return u->version;}
inline Tables*GetTables(unsigned char v){D2_ASSERT(v>=1&&v<=3);return g_aDataTables[v].data;}
inline unsigned*StateBits(StatList*l){return reinterpret_cast<unsigned*>(reinterpret_cast<unsigned char*>(l)+0xB30);}
inline bool HasCorpseState(Unit*u){switch(u->type){case 0:case 1:case 3:if(118<GetTables(u->version)->states){auto l=u->stats;if(l&&l->flags<0)return(StateBits(l)[3]&0x400000)!=0;}break;}return false;}
// Full matched ToggleState29D1C0 on=true branch, constant118; false path remains opaque canonical call.
inline void RestoreCorpseState(Unit*u){D2_ASSERT(u&&u->version>=1&&u->version<=3);if(118>=g_aDataTables[u->version].data->states)return;auto list=u->stats;if(list&&list->flags<0){auto bits=StateBits(list);unsigned old=bits[3];bits[3]=old|0x400000;if(!(old&0x400000)){const unsigned char v=u->version;const unsigned long long offset=(GetTables(v)->states+31)/32;bits[offset+3]|=0x400000;auto record=StateRow(v,118);if(record&&(record->flags&2))u->flagsEx|=8;}}Refresh(u);}
inline int Dead(Unit*u){if(u->flags&0x10000)return 1;switch(u->type){case 0:if(u->mode==0||u->mode==17)return 1;break;case 1:if(u->mode==0||u->mode==12)return 1;break;default:if(u->flagsEx&0x4000000)return 1;}return 0;}
inline int Flag(Unit*u){if(!u)return 0;return(u->flags>>6)&1;}
inline int Cast(Unit*u){if(!u)return -1;return u->castId;}
inline void SetCast(Unit*u,int v){if(u)u->castId=v;}
inline int NextCast(){auto s=g_0000000141D22448;if(!s)return-1;int next=s->castCounter==0x7ffffffe?1:(int)((unsigned)s->castCounter+1u);s->castCounter=next;return next;}
// Complete primary Unknown_004C9D50.cpp254..331, independently source-correlated7input callersFD7F0/FD880. Modern local castId scope and five-input Start/Do calls preserved. All APIs opaque ordinary gameplay; full true Toggle source from matched29D1C0, dynamic state-tail pointer view not invented fixed extent.
// 0x000000014018CEC0
int MISSILE_DoSkillWithTempTarget(Unit*u,int skill,int level,Unit*target,int x,int y,unsigned short mode){
 const unsigned char version=Version(u);auto row=GetSkill(version,skill);if(!row)return 0;
 auto oldTarget=PathTarget(u);const int oldX=FirstX(u),oldY=FirstY(u);const int flag=Flag(u);
 if(target)Target(u,target);else Position(u,(unsigned short)x,(unsigned short)y);
 const int previous=Cast(u);SetCast(u,NextCast());int result=0;
 if(row->flags&8){int toggled=0;if(target&&Dead(target)&&HasCorpseState(target)){toggled=1;Toggle(target,118,0);}if(!Start(u,skill,-1,level,1))goto restore;if(toggled)RestoreCorpseState(target);}
 if(row->startSound>=0)Sound(row->startSound,u,nullptr,nullptr,false);
 if(row->castOverlay>=0&&row->castOverlay<GetTables(version)->overlays)Overlay(u,row->castOverlay,2,0,0,0,0);
 result=DoSkill(u,skill,level,mode,false);
restore:
 SetCast(u,previous);if(oldTarget)Target(u,oldTarget);else Position(u,(unsigned short)oldX,(unsigned short)oldY);
 if(u){if(flag)u->flags|=0x40;else u->flags&=~0x40u;}return result;
}
