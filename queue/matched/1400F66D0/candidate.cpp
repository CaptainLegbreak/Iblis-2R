// iblis: std:c++17
#include "D2Assert.h"
struct Data{char gap[0xE];short level,total;char gap12[2];float current;int elapsed;};
struct Path{char gap[0x48];unsigned flags;};
struct Unit{int type,classId;char gap8[8];Data*data;char gap18[0x20];Path*path;char gap40[0x17D];unsigned char version;};
struct Record_1400C5F30{char gap[0x40];short sub;char gap42[0x3A];int param0,param1,param2;char gap88[0x20];int calc;};
Record_1400C5F30*sub_00000001400C5F30(unsigned char,int); // 0x1400C5F30
struct Object140107760;
void sub_000000014010EBA0(Object140107760*,float); // 0x14010EBA0
// Modern local missile update forwards actual float delta input as proven dispatcher and target tail.
struct Unit_140067500;
Unit*sub_0000000140067500(Unit_140067500*); // 0x140067500
struct D2UnitStrc;
int MISSILE_EvaluateMissileFormula(unsigned char,D2UnitStrc*,D2UnitStrc*,unsigned int,int,int); // 0x14028D750
void sub_00000001400F64D0(Unit*,int,int,int); // 0x1400F64D0
inline Path* Dynamic(Unit*u){D2_ASSERT(u);D2_ASSERT(u->type!=5);return u->path;}
inline int Entered(Path*p){if(p)return p->flags&8;return 0;}
inline int Level(Unit*u){if(u&&u->type==3){auto d=u->data;if(!d)return 0;return d->level;}return 0;}
// Complete primary Client/UNIT/Missile.cpp2114, actual dataset first Evaluate slot and modern float delta forwarded; all four source SpawnFollowUp inputs retained.
// The 0 for sub_00000001400F64D0: the callee never reads it, and what the original passes is not known.
// 0x1400F66D0
void sub_00000001400F66D0(Unit*u,float delta){if(Entered(Dynamic(u))){auto v=u->version;auto row=sub_00000001400C5F30(v,u->classId);if(row&&row->sub>=0){sub_00000001400F64D0(u,row->sub,0,MISSILE_EvaluateMissileFormula(v,reinterpret_cast<D2UnitStrc*>(u),reinterpret_cast<D2UnitStrc*>(sub_0000000140067500(reinterpret_cast<Unit_140067500*>(u))),row->calc,u->classId,Level(u)));}}sub_000000014010EBA0(reinterpret_cast<Object140107760*>(u),delta);}
