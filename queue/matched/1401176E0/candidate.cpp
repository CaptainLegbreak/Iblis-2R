// iblis: std:c++17
#include "D2Assert.h"
struct Data{char gap[0xE];short level,total;char gap12[2];float current;int elapsed;};
struct Path{char gap[0x48];unsigned flags;};
struct Unit{int type,classId;char gap8[8];Data*data;char gap18[0x20];Path*path;char gap40[0x17D];unsigned char version;};
struct Record_1400DD730{char gap[0x40];short sub;char gap42[0x3A];int param0,param1,param2;char gap88[0x20];int calc;};
Record_1400DD730*sub_00000001400DD730(unsigned char,int); // 0x1400DD730
struct Object140128690;
void sub_00000001401300B0(Object140128690*,float); // 0x1401300B0
// Modern local missile update forwards actual float delta input as proven dispatcher and target tail.
struct Unit_14006EC60;
Unit*sub_000000014006EC60(Unit_14006EC60*); // 0x14006EC60
struct D2UnitStrc;
int MISSILE_EvaluateMissileFormula(unsigned char,D2UnitStrc*,D2UnitStrc*,unsigned int,int,int); // 0x1402C1B20
void sub_00000001401174E0(Unit*,int,int,int); // 0x1401174E0
inline Path* Dynamic(Unit*u){D2_ASSERT(u);D2_ASSERT(u->type!=5);return u->path;}
inline int Entered(Path*p){if(p)return p->flags&8;return 0;}
inline int Level(Unit*u){if(u&&u->type==3){auto d=u->data;if(!d)return 0;return d->level;}return 0;}
// Complete primary Client/UNIT/Missile.cpp2114, actual dataset first Evaluate slot and modern float delta forwarded; all four source SpawnFollowUp inputs retained.
// The 0 for sub_00000001401174E0: the callee never reads it, and what the original passes is not known.
// 0x1401176E0
void sub_00000001401176E0(Unit*u,float delta){if(Entered(Dynamic(u))){auto v=u->version;auto row=sub_00000001400DD730(v,u->classId);if(row&&row->sub>=0){sub_00000001401174E0(u,row->sub,0,MISSILE_EvaluateMissileFormula(v,reinterpret_cast<D2UnitStrc*>(u),reinterpret_cast<D2UnitStrc*>(sub_000000014006EC60(reinterpret_cast<Unit_14006EC60*>(u))),row->calc,u->classId,Level(u)));}}sub_00000001401300B0(reinterpret_cast<Object140128690*>(u),delta);}
