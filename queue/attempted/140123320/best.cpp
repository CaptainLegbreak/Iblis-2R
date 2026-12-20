#include "D2Assert.h"
struct Seed_0000000140116E40{unsigned low,high;};
struct MissileData{char a[0xC];short skill,level;};
struct D2UnitStrc{int type,classId;char a8[8];MissileData*data;char a18[0x10];Seed_0000000140116E40 seed;char a30[0xFC];int extra;char a130[0x8D];unsigned char version;};
struct Record_1400DD730{char a[0x4E];short first,last,third;char a54[4];short overlay;char a5A[0x36];int petFilter,typeFilter,mode;};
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
struct Record_14006CAE0{char a[0x3D];unsigned char flags;};
Record_14006CAE0*sub_000000014006CAE0(unsigned char,int); // 0x14006CAE0
// Full source-known CUNIT pet/blocked target roles, modern third skill input retained; both ordinary APIs remain opaque.
int sub_0000000140076FB0(D2UnitStrc*,D2UnitStrc*,int); // 0x140076FB0
int sub_00000001400772D0(D2UnitStrc*,D2UnitStrc*,int); // 0x1400772D0
void sub_00000001400E2380(Unit*,int,int,int,int,int,int); // 0x1400E2380
// Seven-input modern overlay API independently source-proven in matched1FFA40/current complete ordinary callee, stale eighth speed-jitter removed in this build.
inline bool Demon(D2UnitStrc*u){if((u?u->type:-1)!=1)return 0;auto r=sub_000000014006CAE0(u->version,u->classId);if(!r)return 0;return(r->flags&0x20)!=0;}
inline bool Undead(D2UnitStrc*u){if((u?u->type:-1)!=1)return 0;auto r=sub_000000014006CAE0(u->version,u->classId);if(!r)return 0;return(r->flags&8)||(r->flags&0x10);}
// Complete primary Missile.cpp3544 plus local modern type-filter3 and return-mode field98 inferred from entire current ordinary callback. No called-body recovery.
// 0x140123320
int sub_0000000140123320(D2UnitStrc*u,D2UnitStrc*hit){unsigned char version=Version(u);unsigned classId=u?static_cast<unsigned>(u->classId):~0u;auto row=sub_00000001400DD730(version,static_cast<int>(classId));if(!row||!hit)return 1;auto owner=reinterpret_cast<D2UnitStrc*>(sub_000000014006EC60(reinterpret_cast<Unit_14006EC60*>(u)));if(row->petFilter&&owner){const int id=Skill(u);if(sub_0000000140076FB0(owner,hit,id)||sub_00000001400772D0(owner,hit,id)){if(row->overlay>0)sub_00000001400E2380(reinterpret_cast<Unit*>(hit),row->overlay,2,0,0,0,0);return row->mode==1||row->mode==3;}}
 bool allowed=false;switch(hit->type){case 0:allowed=row->typeFilter==0;break;case 1:switch(row->typeFilter){case 0:allowed=true;break;case 1:allowed=Undead(hit);break;case 2:allowed=Demon(hit);break;case 3:allowed=Demon(hit)||Undead(hit);break;}break;}
 if(!allowed)return 0;if(row->first>=0){D2MissileStrc p;memset(&p,0,sizeof p);p.owner=owner;p.origin=u;p.skill=Skill(u);p.level=Level(u);p.castId=Extra(u);p.missile=0xCC;sub_00000001401316E0(&p,0);}return row->mode==2||row->mode==3;}
