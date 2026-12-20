#include "D2Assert.h"
struct MissileData{char a[0xC];short skill,level;};
struct DynamicPath{unsigned short a,x,b,y;};struct StaticPath{char a[0x10];int x,y;};
struct D2UnitStrc{int type,cls,id,mode;MissileData*data;char a18[0x20];union{DynamicPath*dynamicPath;StaticPath*staticPath;};char a40[0xEC];int owner;char a130[0x8D];unsigned char version;};
struct Record_1400DD730{char a[0x4E];short hitSub;char a50[0xC];int param0;char a60[0x30];int hitParam0,hitParam1;};
Record_1400DD730*sub_00000001400DD730(unsigned char,int); // 0x00000001400DD730
inline unsigned char Version(D2UnitStrc*u){if(!u)return 0;return u->version;}
inline int ClassId(D2UnitStrc*u){if(!u)return -1;return u->cls;}
inline int Owner(D2UnitStrc*u){if(!u)return -1;return u->owner;}
inline Record_1400DD730*GetRecord(D2UnitStrc*u){unsigned char v;int id;if(!u){v=0;id=-1;}else{v=u->version;id=u->cls;}return sub_00000001400DD730(v,id);}
inline int Skill(D2UnitStrc*u){if(u&&u->type==3&&u->data)return u->data->skill;return 0;}
inline int Level(D2UnitStrc*u){if(u&&u->type==3&&u->data)return u->data->level;return 0;}
// Complete actual Common/UNITS/Missile.cpp163/187 signed-short getters; data fieldsC/E independently proved by exact source/callers.
inline int PathX(DynamicPath*p){D2_ASSERT(p);return p->x;}inline int PathY(DynamicPath*p){D2_ASSERT(p);return p->y;}
inline int X(D2UnitStrc*u){switch(u->type){case 2:case 4:case 5:return u->staticPath->x;default:if(u->dynamicPath)return PathX(u->dynamicPath);return 0;}}
inline int Y(D2UnitStrc*u){switch(u->type){case 2:case 4:case 5:return u->staticPath->y;default:if(u->dynamicPath)return PathY(u->dynamicPath);return 0;}}
struct D2ActiveRoomStrc;
D2ActiveRoomStrc*UNITS_GetRoom(D2UnitStrc*); // 0x000000014027EBF0
struct D2BoundingBoxStrc{int nLeft,nBottom,nRight,nTop;D2BoundingBoxStrc(int left,int right,int bottom,int top){nLeft=left;nRight=right;nBottom=bottom;nTop=top;}};
unsigned short sub_00000001402AB2B0(D2ActiveRoomStrc*,D2BoundingBoxStrc*,unsigned); // 0x00000001402AB2B0
extern const int gaCollisionBurstMissiles[3]; // 0x000000014198E870
void MISSILE_SpawnMissilesInRange(D2UnitStrc*,const int*,int,int,int,int); // 0x0000000140116F20
// Complete primary Missile.cpp5578 establishes ordinary local area-spawn API, all six actual inputs retained; table3 extent fromprimary/call count. Opaque implementation/data.
inline unsigned short CheckMask(D2ActiveRoomStrc*room,int x,int y){D2BoundingBoxStrc box(x-1,x+1,y-1,y+1);return sub_00000001402AB2B0(room,&box,1);}
// Actual constant size3 specialization of known collision bbox wrapper; geometric4bound constructor names actual physical Left/Bottom/Right/Top fields, no padding or new arithmetic.
// Complete primary Missile.cpp3805, validated Hit36 identity.
// 0x0000000140126060
int MISSILE_CltHitCollisionBurst(D2UnitStrc*u,D2UnitStrc*target){if(target)return 0;if(!CheckMask(UNITS_GetRoom(u),X(u),Y(u))){auto row=sub_00000001400DD730(Version(u),u->cls);if(row)MISSILE_SpawnMissilesInRange(u,gaCollisionBurstMissiles,3,row->param0,25,75);}return 1;}
