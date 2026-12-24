#include "D2Assert.h"
struct Seed_00000001400F5E10{unsigned low,high;};
struct MissileData{char a[0xC];short skill,level;};
struct D2UnitStrc{int type,classId;char a8[8];MissileData*data;char a18[0x10];Seed_00000001400F5E10 seed;char a30[0xFC];int extra;char a130[0x8D];unsigned char version;};
struct Record_1400C5F30{char a[0x4E];short first,last,third;char a54[4];short overlay;char a5A[0x36];int petFilter,typeFilter,mode;};
Record_1400C5F30* sub_00000001400C5F30(unsigned char,int); // 0x1400C5F30
int sub_00000001400F5E10(Seed_00000001400F5E10*,int,int); // 0x1400F5E10
// Complete primary SubmitOwnerRequest role; modern extra plus two zero slots retained. Opaque ordinary client missile API, no body/clobber claim.
void sub_0000000140111270(D2UnitStrc*,int,int,int,int,int,int,int,int); // 0x140111270
inline unsigned char Version(D2UnitStrc*u){if(u)return u->version;return 0;}
inline int ClassId(D2UnitStrc*u){if(u)return u->classId;return -1;}
inline int Skill(D2UnitStrc*u){if(u&&u->type==3){auto data=u->data;if(!data)return 0;return data->skill;}return 0;}
inline int Level(D2UnitStrc*u){if(u&&u->type==3){auto data=u->data;if(!data)return 0;return data->level;}return 0;}
inline int Extra(D2UnitStrc*u){if(u)return u->extra;return -1;}
inline Record_1400C5F30* Record(D2UnitStrc*u){if(!u)return sub_00000001400C5F30(0,-1);return sub_00000001400C5F30(u->version,u->classId);}
extern "C" void* memset(void*,int,unsigned long long);
struct Unit_140067500;
struct Unit;
Unit* sub_0000000140067500(Unit_140067500*); // 0x140067500
struct D2MissileStrc{unsigned flags;D2UnitStrc*owner;D2UnitStrc*origin;D2UnitStrc*target;int missile,x,y,targetX,targetY,gfx,velocity,skill,level,loops;char payload48[0x20];int castId;char payload6C[4];int initializer,initArg,input9;char payload7C[0x1C];};
void* sub_0000000140110210(D2MissileStrc*,int); // 0x140110210
struct Record_1400670E0{char a[0x3D];unsigned char flags;};
Record_1400670E0*sub_00000001400670E0(unsigned char,int); // 0x1400670E0
// Full source-known CUNIT pet/blocked target roles, modern third skill input retained; both ordinary APIs remain opaque.
int sub_000000014006D390(D2UnitStrc*,D2UnitStrc*,int); // 0x14006D390
int sub_000000014006D6C0(D2UnitStrc*,D2UnitStrc*,int); // 0x14006D6C0
void sub_00000001400CAD10(Unit*,int,int,int,int,int,int); // 0x1400CAD10
// Seven-input modern overlay API independently source-proven in matched1FFA40/current complete ordinary callee, stale eighth speed-jitter removed in this build.
inline bool Demon(D2UnitStrc*u){if((u?u->type:-1)!=1)return 0;auto r=sub_00000001400670E0(u->version,u->classId);if(!r)return 0;return(r->flags&0x20)!=0;}
inline bool Undead(D2UnitStrc*u){if((u?u->type:-1)!=1)return 0;auto r=sub_00000001400670E0(u->version,u->classId);if(!r)return 0;return(r->flags&8)||(r->flags&0x10);}
// Complete primary Missile.cpp3544 plus local modern type-filter3 and return-mode field98 inferred from entire current ordinary callback. No called-body recovery.
// 0x140102580
int sub_0000000140102580(D2UnitStrc*u,D2UnitStrc*hit){unsigned char version=Version(u);unsigned classId=u?static_cast<unsigned>(u->classId):~0u;auto row=sub_00000001400C5F30(version,static_cast<int>(classId));if(!row||!hit)return 1;auto owner=reinterpret_cast<D2UnitStrc*>(sub_0000000140067500(reinterpret_cast<Unit_140067500*>(u)));if(row->petFilter&&owner){const int id=Skill(u);if(sub_000000014006D390(owner,hit,id)||sub_000000014006D6C0(owner,hit,id)){if(row->overlay>0)sub_00000001400CAD10(reinterpret_cast<Unit*>(hit),row->overlay,2,0,0,0,0);return row->mode==1||row->mode==3;}}
 bool allowed=false;switch(hit->type){case 0:allowed=row->typeFilter==0;break;case 1:switch(row->typeFilter){case 0:allowed=true;break;case 1:allowed=Undead(hit);break;case 2:allowed=Demon(hit);break;case 3:allowed=Demon(hit)||Undead(hit);break;}break;}
 if(!allowed)return 0;if(row->first>=0){D2MissileStrc p;memset(&p,0,sizeof p);p.owner=owner;p.origin=u;p.skill=Skill(u);p.level=Level(u);p.castId=Extra(u);p.missile=0xCC;sub_0000000140110210(&p,0);}return row->mode==2||row->mode==3;}
