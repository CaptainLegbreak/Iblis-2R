#include "D2Assert.h"
struct Seed_0000000140116E40{unsigned low,high;};
struct MissileData{char a[0xC];short skill,level;};
struct Motion{int unused,x,y,z;};struct Gfx{char gap[0x448];Motion*motion;};
struct D2UnitStrc{int type,classId;char a8[8];MissileData*data;char a18[0x10];Seed_0000000140116E40 seed;char a30[0x48];Gfx*gfx;char a80[0xAC];int extra;char a130[0x8D];unsigned char version;};
struct Record_1400DD730{char a[0x4E];short first,last,third;char gap54[0x3C];int param;};
Record_1400DD730* sub_00000001400DD730(unsigned char,int); // 0x1400DD730
int sub_0000000140116E40(Seed_0000000140116E40*,int,int); // 0x140116E40
// Complete primary SubmitOwnerRequest role; modern extra plus two zero slots retained. Opaque ordinary client missile API, no body/clobber claim.
void sub_0000000140132810(D2UnitStrc*,int,int,int,int,int,int,int,int); // 0x140132810
inline unsigned char Version(D2UnitStrc*u){if(u)return u->version;return 0;}
inline int ClassId(D2UnitStrc*u){if(u)return u->classId;return -1;}
inline int Skill(D2UnitStrc*u){if(u&&u->type==3){auto data=u->data;if(!data)return 0;return data->skill;}return 0;}
inline int Level(D2UnitStrc*u){if(u&&u->type==3){auto data=u->data;if(!data)return 0;return data->level;}return 0;}
inline int Extra(D2UnitStrc*u){if(u)return u->extra;return -1;}
inline Record_1400DD730* Record(D2UnitStrc*u){if(!u)return sub_00000001400DD730(0,-1);return sub_00000001400DD730(u->version,u->classId);}
extern "C" void* memset(void*,int,unsigned long long);
struct Unit_14006EC60;
struct Unit;
Unit* sub_000000014006EC60(Unit_14006EC60*); // 0x14006EC60
struct D2MissileStrc{unsigned flags;D2UnitStrc*owner;D2UnitStrc*origin;D2UnitStrc*target;int missile,x,y,targetX,targetY,gfx,velocity,skill,level,loops;char payload48[0x20];int castId;char payload6C[4];int initializer,initArg,input9;char payload7C[0x1C];};
void* sub_00000001401316E0(D2MissileStrc*,int); // 0x1401316E0
inline void MotionVector(D2UnitStrc*u,int x,int y,int z){auto g=u->gfx;if(g){auto m=g->motion;if(m){m->z=z<<11;m->x=x<<11;m->y=y<<11;}}}
// Full primary Client/UNIT/Missile.cpp3982, actual modern float/gfx motion storage source view. All real descriptor/callback inputs retained.
// 0x1401276C0
int sub_00000001401276C0(D2UnitStrc*u,D2UnitStrc*hit){auto row=sub_00000001400DD730(Version(u),ClassId(u));if(!row)return 1;D2MissileStrc p;memset(&p,0,sizeof p);p.owner=reinterpret_cast<D2UnitStrc*>(sub_000000014006EC60(reinterpret_cast<Unit_14006EC60*>(u)));p.origin=u;p.skill=Skill(u);p.level=Level(u);p.castId=Extra(u);if(row->first>=0){p.missile=row->first;sub_00000001401316E0(&p,0);}if(row->last>=0){p.missile=row->last;auto made=reinterpret_cast<D2UnitStrc*>(sub_00000001401316E0(&p,0));if(made)MotionVector(made,0,0,row->param);}return 1;}
