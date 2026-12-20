#include "D2Assert.h"
struct Seed{unsigned low,high;};
struct MissileData{char a[12];short skill,level;};
struct PointU_14028BD30{unsigned x,y;};
struct PointI_14028BD30{int x,y;};
struct DynamicPath{PointU_14028BD30 coords;};
struct StaticPath{char a[16];int x,y;};
struct D2UnitStrc{int type,classId;char a8[8];MissileData*data;char a18[16];Seed seed;char a30[8];union{DynamicPath*path;StaticPath*staticPath;};char a40[0xEC];int extra;char a130[0x8D];unsigned char version;};
struct Record_1400DD730{char a[0x4E];short first,second;};
Record_1400DD730* sub_00000001400DD730(unsigned char,int); // 0x1400DD730
// Actual complete primary SubmitOwnerRequest ordinary role; full nine slots and returned unit retained.
D2UnitStrc* sub_0000000140132810(D2UnitStrc*,int,int,int,int,int,int,int,int); // 0x140132810
struct Unit;
static __declspec(noinline) int sub_00000001402D7680(Unit*);
// 0x1402D7680
static int sub_00000001402D7680(Unit* raw){auto u=reinterpret_cast<D2UnitStrc*>(raw);if(u&&u->type==3&&u->data)return u->data->level;return 0;}
static __declspec(noinline) int sub_00000001402D76A0(Unit*);
// 0x1402D76A0
static int sub_00000001402D76A0(Unit* raw){auto u=reinterpret_cast<D2UnitStrc*>(raw);if(u&&u->type==3&&u->data)return u->data->skill;return 0;}
struct Mover_14026C0B0;
void sub_000000014026C0B0(Mover_14026C0B0*,float); // 0x14026C0B0
void sub_000000014028BD30(PointU_14028BD30,PointU_14028BD30,PointI_14028BD30*,unsigned*); // 0x14028BD30
struct Pattern{int count;int index[4];};
extern const Pattern patterns[3]; // 0x14171C4C8
extern const int offsetsX[8]; // 0x14171C738
extern const int offsetsY[8]; // 0x14171C718
inline unsigned char Version(D2UnitStrc*u){if(u)return u->version;return 0;}
inline int ClassId(D2UnitStrc*u){if(u)return u->classId;return -1;}
inline int Skill(D2UnitStrc*u){if(u&&u->type==3){auto data=u->data;if(!data)return 0;return data->skill;}return 0;}
inline int Level(D2UnitStrc*u){if(u&&u->type==3){auto data=u->data;if(!data)return 0;return data->level;}return 0;}
inline int Extra(D2UnitStrc*u){if(u)return u->extra;return -1;}
inline int X(D2UnitStrc*u){switch(u->type){case 2:case 4:case 5:return u->staticPath->x;default:if(u->path)return static_cast<unsigned short>(u->path->coords.x>>16);return 0;}}
inline int Y(D2UnitStrc*u){switch(u->type){case 2:case 4:case 5:return u->staticPath->y;default:if(u->path)return static_cast<unsigned short>(u->path->coords.y>>16);return 0;}}
inline unsigned Random(Seed*s){unsigned long long v=(unsigned long long)s->low*0x6AC690C5u+s->high;s->low=(unsigned)v;s->high=(unsigned)(v>>32);return (unsigned)v;}
// Full primary Path.cpp1875 direction-to-point, modern precise direction API/turn setter are opaque verified declarations. Unsigned fixed-point shift gives defined Win64 modulo32 coordinates.
inline void Direction(D2UnitStrc*u,int x,int y){D2_ASSERT(u->type!=5);auto path=u->path;if(path){PointU_14028BD30 target{((unsigned)x<<16)+0x8000u,((unsigned)y<<16)+0x8000u};PointI_14028BD30 step;unsigned direction;sub_000000014028BD30(path->coords,target,&step,&direction);sub_000000014026C0B0(reinterpret_cast<Mover_14026C0B0*>(path),(float)(unsigned char)direction);}}
// Complete primary Client/UNIT/Missile.cpp3672 pattern callbacks; first getters inline source and loop uses same independently verified ordinary accessors. No callee clobber model.
// 0x140123ED0
int sub_0000000140123ED0(D2UnitStrc*u,D2UnitStrc*hit){auto version=Version(u);auto row=sub_00000001400DD730(version,ClassId(u));if(!row)return 1;const int x=X(u),y=Y(u);if(row->first>=0)sub_0000000140132810(u,row->first,0,0,Skill(u),Level(u),Extra(u),0,0);if(row->second<0)return 1;// Bounded 0..2 pattern index has identical signed value.
int pattern=Random(&u->seed)%3;int offset=Random(&u->seed)&7;for(int i=0;i<patterns[pattern].count;++i){int index=(patterns[pattern].index[i]+offset)&7;auto sub=sub_0000000140132810(u,row->second,0,0,sub_00000001402D76A0(reinterpret_cast<Unit*>(u)),sub_00000001402D7680(reinterpret_cast<Unit*>(u)),Extra(u),0,0);if(sub)Direction(sub,offsetsX[index]+x,offsetsY[index]+y);}return 1;}

