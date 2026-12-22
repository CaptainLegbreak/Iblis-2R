#include "D2Assert.h"
struct D2StatListStrc{char p0[0x1C];int flags,state;float expiry;char p28[0x40];D2StatListStrc*next;char p70[0x60];D2StatListStrc*first,*second;};
struct D2UnitStrc{int type,cls,id,mode;char p10[0x3C];unsigned sequenceFrame,frame;char p54[0x10];unsigned frameCount;char p68[0x20];D2StatListStrc*stats;char p90[0x98];unsigned flagsEx;char p12C[0x91];unsigned char version;};
struct Record_1401B7560{char p0[0x162];short overlay,sound;};
struct Record_1401B75D0{char p0[0x12];unsigned char flags;};
struct Tables{char p0[0x2D0];int states;char p2D4[0xF94];int overlays;};
struct D2DataTablesSlotStrc{Tables*tables;void*unused;};
extern D2DataTablesSlotStrc g_aDataTables[4]; // 0x0000000141E14C40
Record_1401B7560*sub_000000014006CD90(unsigned char,int); // 0x000000014006CD90
Record_1401B75D0*sub_00000001401B75D0(unsigned char,int); // 0x00000001401B75D0
void sub_00000001400E2380(D2UnitStrc*,int,int,int,int,int,int); // 0x00000001400E2380
// iblis: differs modern seven-slot overlay API independently established by complete current callers; all actual seven retained.
void sub_000000014010F530(int,void*,void*,void*,bool); // 0x000000014010F530
D2StatListStrc*sub_0000000140253420(unsigned,unsigned,int,unsigned); // 0x0000000140253420
void sub_0000000140253E30(D2UnitStrc*,D2StatListStrc*,int); // 0x0000000140253E30
void sub_0000000140255AD0(D2StatListStrc*,void(*)(unsigned char,D2UnitStrc*,int,D2StatListStrc*)); // 0x0000000140255AD0
// iblis: differs supplied ordinary213000/430240/4509B0 parent typedefs prove leading dataset, unit, state, statlist FOUR callback slots; old three-slot declarations omit leading dataset. Setter remains opaque unchanged.
void ToggleStateOff(unsigned char,D2UnitStrc*,int,D2StatListStrc*); // 0x00000001401BD060
// iblis: differs complete matched callback forwards physical second input as unit and third as state, ignoring first and any fourth. Full four-slot dataset/unit/state/list type independently proved by ordinary callback-registration parents; fourth ignored by this existing body. No callback body rework.
// ADDRESS only: source SkillDesc preceding callback and ordinary stat-removal typedefs prove four-slot signature; no callback body included.
void sub_00000001402AA2B0(D2UnitStrc*); // 0x00000001402AA2B0
struct Unit_140076480;struct Room_140076480;
Room_140076480* sub_0000000140076480(Unit_140076480*); // 0x0000000140076480
__forceinline Tables*GetTables(unsigned char v){D2_ASSERT(v>=1&&v<=3);return g_aDataTables[v].tables;}
inline unsigned char Version(D2UnitStrc*u){if(!u)return 0;return u->version;}
__forceinline unsigned*StateBits(D2StatListStrc*p){return reinterpret_cast<unsigned*>(reinterpret_cast<unsigned char*>(p)+0xB30);}
inline int CheckState(D2UnitStrc*u,int state){if(!u)return 0;switch(u->type){case 0:case 1:case 3:if(state<GetTables(u->version)->states){auto p=u->stats;return p&&p->flags<0&&(StateBits(p)[unsigned(state)>>5]&(1u<<(unsigned(state)&31)))!=0;}default:return 0;}}
inline D2StatListStrc*GetStateList(D2UnitStrc*u,int state){D2_ASSERT(u);auto p=u->stats;if(p&&p->flags<0&&state){for(auto it=p->first;it;it=it->next)if(it->state==state)return it;for(auto it=p->second;it;it=it->next)if(it->state==state)return it;}return nullptr;}
__forceinline void EnableState(D2UnitStrc*u,int state){if(state<0)return;D2_ASSERT(u);if(state<GetTables(u->version)->states){auto list=u->stats;if(list&&list->flags<0&&state<511){unsigned long long index=static_cast<unsigned long long>(state)>>5;unsigned mask=1u<<(unsigned(state)&31);unsigned old=StateBits(list)[index];StateBits(list)[index]=old|mask;if(!(old&mask)){auto version=u->version;unsigned long long offset=(GetTables(version)->states+31)/32;StateBits(list)[index+offset]|=mask;auto record=sub_00000001401B75D0(version,state);if(record&&(record->flags&2))u->flagsEx|=8;}}sub_00000001402AA2B0(u);}}
inline void AnimationFrame(D2UnitStrc*u,int frame){unsigned value=(u->sequenceFrame&255)+(frame<<8);u->sequenceFrame=value;u->frame=value;}
inline void Expiry(D2StatListStrc*p,int frame){if(frame>0)p->flags|=2;p->expiry=float(frame);}
// A skill start function: plays the skill's overlay and sound when the unit does not have state 216 yet, then either adds
// the state through a new stat list or, when the unit has it, restarts the animation and lets the list expire.
// 0x00000001401BD070
int sub_00000001401BD070(D2UnitStrc*u,int skill,int level){auto version=Version(u);auto row=sub_000000014006CD90(version,skill);if(!row)return 0;
 if(!sub_0000000140076480(reinterpret_cast<Unit_140076480*>(u)))return 0;
 if(!CheckState(u,216)){if(row->overlay>0&&row->overlay<GetTables(version)->overlays)sub_00000001400E2380(u,row->overlay,2,0,0,0,0);if(row->sound>0)sub_000000014010F530(row->sound,0,0,0,0);}
 auto list=GetStateList(u,216);if(!list){list=sub_0000000140253420(2,20,u?u->type:6,u?unsigned(u->id):~0u);if(!list)return 0;sub_0000000140253E30(u,list,1);sub_0000000140255AD0(list,ToggleStateOff);list->state=216;EnableState(u,216);return 1;}
 AnimationFrame(u,8);u->frameCount=0x700;Expiry(list,7);return 1;}
