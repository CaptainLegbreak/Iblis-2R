#include "D2Assert.h"
struct D2UnitStrc;struct Object_1402019A0;
struct Path{unsigned short r0,x,r4,y;char gap8[8];int staticX,staticY;};
struct MissileData{unsigned short r0,r2,streamId,streamRange;char gap8[0x28];int targetX,targetY;};
struct Gfx;struct Unit{int type,cls,id,mode;MissileData*data;char gap18[0x20];Path*path;char gap40[0x38];Gfx*gfx;char gap80[0xA4];unsigned flags;char gap128[4];int castId;char gap130[0x8D];unsigned char version;};
struct Record_1401B7560{char prefix[0x84];int rangeCalc;char gap88[0xB8];short missileA,missileB,missileC;char gap146[0x4A];int calc0,calc1;char gap198[0x20];int params[8];};
Record_1401B7560*sub_000000014006CD90(unsigned char,int); // 0x14006CD90
// iblis: differs same actual Skills record fields range84/missile140/142/calc190/194.
int sub_00000001401B7730(Unit*,int*,int*); // 0x1401B7730
// iblis: differs actual Unit prefix identity, complete source-known target position API opaque.
int sub_00000001402C1610(unsigned char,Object_1402019A0*,int,int,int); // 0x1402C1610
struct D2MissileStrc{unsigned flags;D2UnitStrc*owner,*origin,*target;int missile,x,y,targetX,targetY,gfx,velocity,skill,level,loops;unsigned unused48,unused4C;int frame,activate,attack,range,light;char gap64[4];int castId;char gap6C[4];int initializer,initArg;char payload78[0x20];};
static_assert(sizeof(D2MissileStrc)==0x98,"actual standard spawn descriptor");
void*sub_00000001401316E0(D2MissileStrc*,int); // 0x1401316E0
// Known modern local CreateClientMissile API, observed second zero input preserved.
inline unsigned char Version(Unit*u){if(!u)return 0;return u->version;}
inline int Evaluate(unsigned char v,Unit*u,int calc,int id,int level){return sub_00000001402C1610(v,reinterpret_cast<Object_1402019A0*>(u),calc,id,level);}
__forceinline int X(Unit*u){switch(u->type){case 2:case 4:case 5:return u->path->staticX;default:if(u->path)return u->path->x;return 0;}}
__forceinline int Y(Unit*u){switch(u->type){case 2:case 4:case 5:return u->path->staticY;default:if(u->path)return u->path->y;return 0;}}
struct Tables{char gap[0x1160];int missiles;};struct Slot{Tables*t;void*other;};extern Slot g_aDataTables[4]; // 0x141E14C40
// iblis: differs actual16B slots/missileCount1160.
__forceinline int Count(unsigned char v){D2_ASSERT(v>=1&&v<=3);return g_aDataTables[v].t->missiles;}
struct Unit_140076480;struct Room_140076480;
Room_140076480*sub_0000000140076480(Unit_140076480*); // 0x140076480
int sub_0000000140200DF0(Unit*,int); // 0x140200DF0
inline int Type(Unit*u){if(!u)return 6;return u->type;}
inline unsigned Guid(Unit*u){if(!u)return ~0u;return static_cast<unsigned>(u->id);}
inline int*TargetXValue(Unit*u){if(Type(u)!=3||!u->data)return nullptr;return &u->data->targetX;}
inline int*TargetYValue(Unit*u){if(Type(u)!=3||!u->data)return nullptr;return &u->data->targetY;}
inline void TargetX(Unit*u,int v){auto p=TargetXValue(u);if(p)*p=v;}
inline void TargetY(Unit*u,int v){auto p=TargetYValue(u);if(p)*p=v;}
struct Vec3{int x,y,z;};struct Motion{unsigned flags;Vec3 a,b;char gap1C[0xC];Vec3 c;};
struct Gfx{char gap[0x448];Motion*motion;};
int sub_00000001402E4EE0(unsigned char,int,int); // 0x1402E4EE0
// Ordinary source-known MissileTbls637 velocity-by-level API, full three modern inputs retained, opaque.
extern int g_ringX[64]; // 0x14171C2D0
extern int g_ringY[64]; // 0x14171C600
inline Gfx*Graphics(Unit*u){if(!u)return nullptr;return u->gfx;}
inline Motion*GetMotion(Unit*u){auto g=Graphics(u);if(g)return g->motion;return nullptr;}
// Non-original ordinary flag-value boundary; same single read/publication and bits.
inline unsigned Replaced(unsigned flags){return(flags&~1u)|8u;}
inline void Replace(Unit*u){auto m=GetMotion(u);if(m){unsigned flags=Replaced(m->flags);m->flags=flags;}}
inline void Clear(Unit*u){auto m=GetMotion(u);if(m)m->flags&=~0x20u;}
inline void B(Unit*u){auto m=GetMotion(u);if(m){m->b.x=0;m->b.y=0;m->b.z=-6*2048;}}
inline void C(Unit*u){auto m=GetMotion(u);if(m){m->c.x=0;m->c.y=0;m->c.z=0;}}
inline void A(Unit*u){auto m=GetMotion(u);if(m){m->a.x=0;m->a.y=0;m->a.z=0x78*2048;}}
// Complete primary SkillsMon.cpp412 +actual nullable Gfx/GetMotion and GfxUtil motion setters, ordinary local visual effects.
// 0x1401C4C10
int sub_00000001401C4C10(Unit*u,int id,int level){auto v=Version(u);auto row=sub_000000014006CD90(v,id);if(!row)return 0;int missile=row->missileA;if(missile<0||missile>=Count(v))return 0;if(u)u->flags|=0x40;if(!sub_0000000140076480(reinterpret_cast<Unit_140076480*>(u)))return 0;int velocity=sub_00000001402E4EE0(v,missile,level);D2MissileStrc p={};p.flags=3;p.x=X(u);p.y=Y(u);p.missile=missile;p.level=level;p.flags|=4;p.owner=reinterpret_cast<D2UnitStrc*>(u);p.skill=id;p.velocity=velocity;for(int i=0;i<64;++i){p.targetX=g_ringX[i];p.targetY=g_ringY[i];auto made=reinterpret_cast<Unit*>(sub_00000001401316E0(&p,0));if(made){Replace(made);Clear(made);B(made);C(made);A(made);}}return 1;}
