// iblis: std:c++17
#include "D2Assert.h"
struct Data{char gap[0xC];short skill,level;};
struct Path{char gap[0x48];unsigned flags;char gap4C[0x34];float direction,newDirection;};
struct Unit{int type,classId;char gap8[8];Data*data;char gap18[0x10];unsigned low,high;char gap30[8];Path*path;char gap40[0xEC];int extra;};
Unit* sub_0000000140132810(Unit*,int,int,int,int,int,int,int,int); // 0x140132810
// iblis: differs complete ordinary SubmitOwnerRequest returns created Unit*, as primary RolledRequest consumes its path; same nine physical inputs.
__forceinline unsigned long long Random(Unit*u){unsigned long long n=0x6AC690C5ull*u->low+u->high;u->low=(unsigned)n;u->high=(unsigned)(n>>32);return n;}
inline int Skill(Unit*u){if(u&&u->type==3){auto d=u->data;if(!d)return 0;return d->skill;}return 0;}
inline int Level(Unit*u){if(u&&u->type==3){auto d=u->data;if(!d)return 0;return d->level;}return 0;}
inline Path* Dynamic(Unit*u){D2_ASSERT(u->type!=5);return u->path;}
inline float Direction(Path*p){if(!p)return 0;return p->direction;}
inline void SetDirection(Path*p,unsigned char d){if(p){unsigned char v=d&0x3F;p->direction=v;p->newDirection=v;}}
inline void Rotate(Path*p,int reset){if(p){if(!reset)p->flags|=0x40;else p->flags&=~0x40;}}
// Complete primary Client/UNIT/Missile.cpp5225; modern float direction storage labelled, actual source RNG draw/order and nine request inputs retained.
// 0x14012B2C0
int sub_000000014012B2C0(Unit*u,Unit*unusedHit){D2_ASSERT(u);if((int)((unsigned)Random(u)%2)>0)return 1;int base=u->classId+1; int missile=base+(unsigned)Random(u)%2;auto made=sub_0000000140132810(u,missile,0,0,Skill(u),Level(u),u->extra,0,0);if(made){auto path=Dynamic(u);auto next=Dynamic(made);SetDirection(next,(unsigned char)(int)Direction(path));Rotate(next,0);}return 1;}
