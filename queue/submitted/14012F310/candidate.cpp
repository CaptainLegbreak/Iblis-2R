#include "D2Assert.h"
struct Data{char gap[0xE];short level,total;char gap12[2];float current;int elapsed;};
struct Path{char gap[0x48];unsigned flags;};
struct Unit{int type,classId;char gap8[8];Data*data;char gap18[0x20];Path*path;char gap40[0x17D];unsigned char version;};
Unit* sub_000000014012F2A0(Unit* unit); // 0x14012F2A0
void sub_000000014028DB20(Unit* unit, Unit* other); // 0x14028DB20
struct Object140128690;
void sub_00000001401300B0(Object140128690*,float); // 0x1401300B0
// Modern local missile update forwards actual float delta input as proven dispatcher and target tail.
extern "C" float ceilf(float); // 0x1415A72F8
inline Data* MissileData(Unit*u){if(!u)return nullptr;if(u->type!=3)return nullptr;return u->data;}
inline void SetElapsed(Unit*u,int n){auto d=MissileData(u);if(d)d->elapsed=n;}
inline int Remaining(Unit*u){if(!u||u->type!=3)return 0;auto d=u->data;if(!d)return 0;return d->total-(int)ceilf(d->current/40.0f);}
// Follows the missile's source unit when there is one, stores how many frames it has flown and runs the shared update.
// 0x14012F310
void sub_000000014012F310(Unit* u, float delta)
{
    if (Unit* source = sub_000000014012F2A0(u))
        sub_000000014028DB20(u, source);
    SetElapsed(u, Remaining(u));
    sub_00000001401300B0(reinterpret_cast<Object140128690*>(u), delta);
}
