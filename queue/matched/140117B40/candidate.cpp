#include "D2Assert.h"
struct Data{char gap[0xE];short level,total;char gap12[2];float current;int elapsed;};
struct Path{char gap[0x48];unsigned flags;};
struct Unit{int type,classId;char gap8[8];Data*data;char gap18[0x20];Path*path;char gap40[0x17D];unsigned char version;};
struct Record_1400DD730{char gap[0x40];short sub;char gap42[0x3A];int param0,param1,param2;char gap88[0x20];int calc;};
Record_1400DD730*sub_00000001400DD730(unsigned char,int); // 0x1400DD730
struct Object140128690;
void sub_00000001401300B0(Object140128690*,float); // 0x1401300B0
// Modern local missile update forwards actual float delta input as proven dispatcher and target tail.
extern "C" float ceilf(float); // 0x1415A72F8
void sub_0000000140117820(Unit*,int,int,int,int); // 0x140117820
inline int FramesLeft(Unit*u){if(u&&u->type==3){auto d=u->data;if(!d)return 0;return (int)ceilf(d->current/40.0f);}return 0;}
inline int TotalFrames(Unit*u){if(u&&u->type==3){auto d=u->data;if(!d)return 0;return d->total;}return 0;}
inline Data* MissileData(Unit*u){if(!u)return nullptr;if(u->type!=3)return nullptr;return u->data;}
inline void SetElapsed(Unit*u,int n){auto d=MissileData(u);if(d)d->elapsed=n;}
inline int Remaining(Unit*u){if(!u||u->type!=3)return 0;auto d=u->data;if(!d)return 0;return d->total-(int)ceilf(d->current/40.0f);}
// Complete primary Client/UNIT/Missile.cpp2130, actual modern elapsed-frame update and float delta explicitly labelled version additions.
// 0x140117B40
void sub_0000000140117B40(Unit*u,float delta){unsigned char v;unsigned id;if(!u){v=0;id=~0u;}else{id=(unsigned)u->classId;v=u->version;}auto row=sub_00000001400DD730(v,(int)id);if(row){sub_0000000140117820(u,row->param0,row->param1,row->param2,row->sub);SetElapsed(u,Remaining(u));}sub_00000001401300B0((Object140128690*)u,delta);}
