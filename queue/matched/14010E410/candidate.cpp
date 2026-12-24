#include "D2Assert.h"
struct Data{char gap[0xE];short level,total;char gap12[2];float current;int elapsed;};
struct Path{char gap[0x48];unsigned flags;};
struct Unit{int type,classId;char gap8[8];Data*data;char gap18[0x20];Path*path;char gap40[0x17D];unsigned char version;};
Unit* sub_000000014010E380(Unit* unit); // 0x14010E380
void sub_0000000140246AF0(Unit* unit, Unit* other); // 0x140246AF0
struct Object140107760;
void sub_000000014010EBA0(Object140107760*,float); // 0x14010EBA0
// Modern local missile update forwards actual float delta input as proven dispatcher and target tail.
extern "C" float ceilf(float); // 0x141518C38
inline Data* MissileData(Unit*u){if(!u)return nullptr;if(u->type!=3)return nullptr;return u->data;}
inline void SetElapsed(Unit*u,int n){auto d=MissileData(u);if(d)d->elapsed=n;}
inline int Remaining(Unit*u){if(!u||u->type!=3)return 0;auto d=u->data;if(!d)return 0;return d->total-(int)ceilf(d->current/40.0f);}
// Follows the missile's source unit when there is one, stores how many frames it has flown and runs the shared update.
// 0x14010E410
void sub_000000014010E410(Unit* u, float delta)
{
    if (Unit* source = sub_000000014010E380(u))
        sub_0000000140246AF0(u, source);
    SetElapsed(u, Remaining(u));
    sub_000000014010EBA0(reinterpret_cast<Object140107760*>(u), delta);
}
