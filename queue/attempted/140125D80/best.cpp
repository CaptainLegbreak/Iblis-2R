#include "D2Assert.h"
struct Seed_0000000140116E40{unsigned low,high;};
struct MissileData{char a[0xC];short skill,level;char gap10[0x20];int targetX,targetY;};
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
__forceinline unsigned long long FullRandom(Seed_0000000140116E40*s){unsigned long long n=0x6AC690C5ull*s->low+s->high;s->low=(unsigned)n;s->high=(unsigned)(n>>32);return n;}
__forceinline unsigned Random(Seed_0000000140116E40*s){unsigned long long n=0x6AC690C5ull*s->low+s->high;s->high=(unsigned)(n>>32);s->low=(unsigned)n;return (unsigned)n;}
__forceinline unsigned Limited(Seed_0000000140116E40*s,int max){if(max<=0)return 0;if((max-1)&max)return Random(s)%max;return Random(s)&(max-1);}
inline int* TargetXValue(D2UnitStrc*u){if(!u||u->type!=3||!u->data)return nullptr;return &u->data->targetX;}
inline int TargetX(D2UnitStrc*u){auto p=TargetXValue(u);if(p)return *p;return 0;}
inline const int& MaxRef(const int&a,const int&b){return a<b?b:a;}
// Full primary Client/UNIT/Missile.cpp1459, ordinary local visual Scatter; real source Limited helper and152B descriptor retained.
// Modern signed bit-pattern bound computation labelled to avoid C++ overflow for extreme data; actual native low32 arithmetic preserved.
// 0x140125D80
int sub_0000000140125D80(D2UnitStrc*u,D2UnitStrc*unusedHit){unsigned char v;unsigned id;if(!u){v=0;id=~0u;}else{v=u->version;id=(unsigned)u->classId;}auto row=sub_00000001400DD730(v,(int)id);if(row&&row->first>=0){auto owner=reinterpret_cast<D2UnitStrc*>(sub_000000014006EC60(reinterpret_cast<Unit_14006EC60*>(u)));if(!owner)return 1;D2MissileStrc p;memset(&p,0,sizeof p);p.flags=0x102;p.missile=row->first;p.owner=owner;p.origin=u;p.skill=Skill(u);p.castId=Extra(u);int spread=MaxRef(row->param,3);int count=TargetX(u);for(int i=0;i<count;++i){p.level=(unsigned)FullRandom(&u->seed)%5+1;int bound=(int)(2u*(unsigned)spread+1u);int x=Limited(&u->seed,bound)-spread;p.targetX=x;int y=Limited(&u->seed,bound)-spread;p.targetY=y;if(!x&&!y)p.targetX=Limited(&u->seed,spread)+1;sub_00000001401316E0(&p,0);}}return 1;}
