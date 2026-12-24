#include "D2Assert.h"
// Complete primary Client/SKILLS/SkillsMon.cpp930/1153/1218; source-controlled ClientDo75/78/79.
struct Skill{char a[0x24];int x,y;};struct Skills{char a[0x18];Skill*used;};
struct D2UnitStrc{char a[0x100];Skills*skills;char b[0x24];int owner;char c[0x8D];unsigned char version;};
struct Record_1401B7560{char a[0x140];short missileA,missileB;char b[0x20];short sound;char c[0x52];int param[4];};

Record_1401B7560* sub_0000000140067390(unsigned char,int); // 0x0000000140067390
inline unsigned char Version(D2UnitStrc*u){if(!u)return 0;return u->version;}
inline Skill*Used(D2UnitStrc*u){D2_ASSERT(u);auto s=u->skills;if(!s)return nullptr;return s->used;}
void SCMD_StartTimedEffect(int,int,int,int); // 0x0000000140127B10
// Positive full primary GAME/View349: screen effect magnitude/fadein/hold/fadeout, opaque unchanged, no network implementation.
inline int Param(unsigned char v,int id,int index){auto rec=sub_0000000140067390(v,id);return !rec?0:rec->param[index];}
// Modern timing is physical unsigned32 multiplication/division, preserving modular low32 product as native MUL/SHR.
// 0x00000001401B9920
int SKILLSMON_SetParamTimes(D2UnitStrc*u,int id,int level){auto v=Version(u);const int p=Param(v,id,0);const unsigned t1=unsigned(Param(v,id,1))*1000/25;const unsigned t2=unsigned(Param(v,id,2))*1000/25;const unsigned t3=unsigned(Param(v,id,3))*1000/25;SCMD_StartTimedEffect(p,t1,t2,t3);return 1;}
