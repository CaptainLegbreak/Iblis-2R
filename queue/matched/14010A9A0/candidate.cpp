#include "D2Assert.h"
struct Seed_00000001400F5E10{unsigned low,high;};
struct MissileData{char a[0xC];short skill,level;};
struct D2UnitStrc{int type,classId;char a8[8];MissileData*data;char a18[0x10];Seed_00000001400F5E10 seed;char a30[0xFC];int extra;char a130[0x8D];unsigned char version;};
struct Record_1400C5F30{char a[0x4E];short first,last;};
Record_1400C5F30* sub_00000001400C5F30(unsigned char,int); // 0x1400C5F30
int sub_00000001400F5E10(Seed_00000001400F5E10*,int,int); // 0x1400F5E10
// Complete primary SubmitOwnerRequest role; modern extra plus two zero slots retained. Opaque ordinary client missile API, no body/clobber claim.
D2UnitStrc* sub_0000000140111270(D2UnitStrc*, int, int, int, int, int, int, int, int); // 0x140111270
inline unsigned char Version(D2UnitStrc*u){if(u)return u->version;return 0;}
inline int ClassId(D2UnitStrc*u){if(u)return u->classId;return -1;}
inline int Skill(D2UnitStrc*u){if(u&&u->type==3){auto data=u->data;if(!data)return 0;return data->skill;}return 0;}
inline int Level(D2UnitStrc*u){if(u&&u->type==3){auto data=u->data;if(!data)return 0;return data->level;}return 0;}
inline int Extra(D2UnitStrc*u){ return !u ? 0xFFFFFFFFu : u->extra; }
inline Record_1400C5F30* Record(D2UnitStrc*u){if(!u)return sub_00000001400C5F30(0,-1);return sub_00000001400C5F30(u->version,u->classId);}
int SKILLS_ScatterRequestsAroundTarget(D2UnitStrc*,int,int,int,int,int,int); // 0x140184EA0
// Complete primary Missile.cpp5292, both modern request APIs keep all actual inputs; getters reload after opaque Scatter.
// 0x14010A9A0
int sub_000000014010A9A0(D2UnitStrc*u,D2UnitStrc*hit){if(hit)return 0;SKILLS_ScatterRequestsAroundTarget(u,0x16D,3,6,Skill(u),Level(u),Extra(u));sub_0000000140111270(u, 0x16E, 0, 0, Skill(u), Level(u), Extra(u), 0, 0);return 1;}
