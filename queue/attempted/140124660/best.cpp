#include "D2Assert.h"
struct Seed_0000000140116E40{unsigned low,high;};
struct MissileData{char a[0xC];short skill,level;};
struct D2UnitStrc{int type,classId;char a8[8];MissileData*data;char a18[0x10];Seed_0000000140116E40 seed;char a30[0xFC];int extra;char a130[0x8D];unsigned char version;};
struct Record_1400DD730{char a[0x4E];short first,last;};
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
// Full primary Client/UNIT/Missile.cpp1286 random hit sub-missile, actual signed-short row fields and nine physical request inputs.
// 0x140124660
int sub_0000000140124660(D2UnitStrc*u,D2UnitStrc*hit){auto row=Record(u);if(row&&row->first>=0){int missile=row->first;if(row->last>row->first){D2_ASSERT(u);missile=sub_0000000140116E40(&u->seed,missile,row->last);}sub_0000000140132810(u,missile,0,0,Skill(u),Level(u),Extra(u),0,0);}return 1;}



