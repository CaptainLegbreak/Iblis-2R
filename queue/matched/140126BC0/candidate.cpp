#include "D2Assert.h"
struct Seed_0000000140116E40{unsigned low,high;};
struct MissileData{char a[0xC];short skill,level;};
struct D2UnitStrc{int type,classId;char a8[8];MissileData*data;char a18[0x10];Seed_0000000140116E40 seed;char a30[8];void*path;char a40[0xEC];int extra;char a130[0x8D];unsigned char version;};
struct Record_1400DD730{char a[0x4E];short first;char a50[0x40];int base,per;};
Record_1400DD730* sub_00000001400DD730(unsigned char,int); // 0x1400DD730
int sub_0000000140116E40(Seed_0000000140116E40*,int,int); // 0x140116E40
// Complete primary SubmitOwnerRequest role; modern extra plus two zero slots retained. Opaque ordinary client missile API, no body/clobber claim.
D2UnitStrc*sub_0000000140132810(D2UnitStrc*u,int missile,int x,int y,int skill,int level,int castId,int input8,int input9);   // 0x0000000140132810
inline unsigned char Version(D2UnitStrc*u){if(u)return u->version;return 0;}
inline int ClassId(D2UnitStrc*u){if(u)return u->classId;return -1;}
inline int Skill(D2UnitStrc*u){if(u&&u->type==3){if(!u->data)return 0;return u->data->skill;}return 0;}
inline int Level(D2UnitStrc*u){if(u&&u->type==3){if(!u->data)return 0;return u->data->level;}return 0;}
inline int Extra(D2UnitStrc*u){if(u)return u->extra;return -1;}
inline Record_1400DD730* Record(D2UnitStrc*u){if(!u)return sub_00000001400DD730(0,-1);return sub_00000001400DD730(u->version,u->classId);}
extern "C" void* memset(void*,int,unsigned long long);
struct Unit_14006EC60;
struct Unit;
Unit* sub_000000014006EC60(Unit_14006EC60*); // 0x14006EC60
struct D2MissileStrc{unsigned flags;D2UnitStrc*owner;D2UnitStrc*origin;D2UnitStrc*target;int missile,x,y,targetX,targetY,gfx,velocity,skill,level,loops;char payload48[0x20];int castId;char payload6C[4];int initializer,initArg,input9;char payload7C[0x1C];};
void* sub_00000001401316E0(D2MissileStrc*,int); // 0x1401316E0
struct DynamicPath{unsigned short z,x,z4,y;};struct StaticPath{char a[16];int x,y;};
inline int X(D2UnitStrc*u){switch(u->type){case 2:case 4:case 5:return reinterpret_cast<StaticPath*>(u->path)->x;default:if(u->path)return reinterpret_cast<DynamicPath*>(u->path)->x;return 0;}}
inline int Y(D2UnitStrc*u){switch(u->type){case 2:case 4:case 5:return reinterpret_cast<StaticPath*>(u->path)->y;default:if(u->path)return reinterpret_cast<DynamicPath*>(u->path)->y;return 0;}}
struct Record_1401B7560{char a[0x19C];int calc3;};
Record_1401B7560*sub_000000014006CD90(unsigned char,int); // 0x14006CD90
struct Object_1402019A0;
int sub_00000001402C1610(unsigned char,Object_1402019A0*,int,int,int); // 0x1402C1610
// Full ordinary CreateSpiralMissiles role, complete primary Skills.cpp1989, opaque unchanged two-formal API.
void sub_00000001401BBAE0(int,D2MissileStrc*); // 0x1401BBAE0
// Full primary Client/UNIT/Missile.cpp927 SpiralGrid, source-known opaque Spiral helper. Modern initializer1 replaces actual capped charged-path callback, complete152B descriptor.
// 0x140126BC0
int sub_0000000140126BC0(D2UnitStrc*u,D2UnitStrc*hit){unsigned char version;unsigned classId;if(!u){version=0;classId=~0u;}else{version=u->version;classId=static_cast<unsigned>(u->classId);}auto row=sub_00000001400DD730(version,static_cast<int>(classId));if(!row||row->first<0||row->base<=0)return 1;D2MissileStrc p;memset(&p,0,sizeof p);p.flags=3;p.x=X(u);p.y=Y(u);p.skill=Skill(u);p.owner=reinterpret_cast<D2UnitStrc*>(sub_000000014006EC60(reinterpret_cast<Unit_14006EC60*>(u)));p.missile=row->first;p.level=Level(u);p.castId=Extra(u);if(row->per)p.initializer=1;sub_00000001401BBAE0(row->base,&p);return 1;}
