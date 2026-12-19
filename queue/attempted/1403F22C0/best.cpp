// iblis: std:c++17
#include "D2Assert.h"
struct Game{char pad[0x106];unsigned char version;};struct DynamicPath{unsigned short pad0,x,pad4,y;char pad8[0x40];unsigned flags;};struct StaticPath{char pad[0x10];int x,y;};struct MissileData{char pad[0xC];short skill,level;char pad10[0x20];int step;};
struct Unit{int type,classId,id,mode;MissileData*data;char pad18[0x20];union{DynamicPath*path;StaticPath*fixed;};char pad40[0xA8];int ownerType,ownerId;char padF0[0x38];unsigned flagsEx;int context;};
struct Record_1400DD730{char pad[0x3A];short sub;char pad3C[0x20];int param[3];char pad68[0x164];};
Record_1400DD730* sub_00000001400DD730(unsigned char,int); // 0x00000001400DD730
int sub_00000001403F17D0(Game*,Unit*); // 0x00000001403F17D0
// iblis: differs source-proven ordinary game/unit prefix and real collisionhandler int result, full twoformals retained.
inline int Level(Unit*u){auto data=(u&&u->type==3)?u->data:nullptr;if(!data)return 0;return data->level;}
inline int SkillId(Unit*u){auto data=(u&&u->type==3)?u->data:nullptr;if(!data)return 0;return data->skill;}
inline int ClassId(Unit*u){if(!u)return -1;return u->classId;}
Unit* Server(Game*,int,int); // 0x00000001403772D0
// iblis: differs actual source-known game/unit pointers and pointer result, all3formals retained.
inline Unit* Owner(Game*g,Unit*u){if(!u||!(u->flagsEx&0x400))return nullptr;return Server(g,u->ownerType,u->ownerId);}
extern "C" void* memset(void*,int,unsigned long long);
// Non-original partial modern parameter record uses observed default memberinitializers78/8C/90; actual supported extent98/field offsets from submitted402010.
struct D2MissileStrc{unsigned flags;Unit*owner;Unit*origin;Unit*target;int missile,x,y,targetX,targetY,gfx,velocity,skill,level;char pad44[0x24];int castId;char pad6C[0xC];int default78;char pad7C[0x10];unsigned char default8C;char pad8D[3];int default90;char pad94[4];};
Unit* Create(Game*,D2MissileStrc*); // 0x0000000140407790
// iblis: differs equivalent source-known gameplay gamepointer; full actual parameterrecord API.
inline int X(Unit*u){switch(u->type){case 2:case 4:case 5:return u->fixed->x;default:if(u->path){D2_ASSERT(u->path);return u->path->x;}return 0;}}
inline int Y(Unit*u){switch(u->type){case 2:case 4:case 5:return u->fixed->y;default:if(u->path){D2_ASSERT(u->path);return u->path->y;}return 0;}}
inline DynamicPath* Path(Unit*u){D2_ASSERT(u);D2_ASSERT(u->type!=5);return u->path;}
inline int NewSubtile(DynamicPath*p){if(!p)return 0;return p->flags&8;}

inline int ReadStep(int*p){if(!p)return 0;return *p;}
inline void WriteStep(int*p,int value){if(p)*p=value;}
inline int Step(Unit*u){if(u&&u->type==3&&u->data)return ReadStep(&u->data->step);return 0;}
inline void SetStep(Unit*u,int value){if(u&&u->type==3&&u->data)WriteStep(&u->data->step,value);}
// Non-original partial modern direction-value pointer view preserves source-known missile step inheritance (supportedunpaired458360); native nullable member access is explicit, not an original wrapper identity claim.
// Full primaryMissMode4465/005AE680 +supportedunpaired458360 (retail castId and sub-missile direction inheritance). Actual current nullable path guard is retained; no obsolete93847 pathassert.
// 0x00000001403F22C0
int MISSMODE_SrvDo06_MoltenBoulder_FireWallMaker(Game*g,Unit*u){auto owner=Owner(g,u);if(!owner)return 2;D2_ASSERT(u);auto row=sub_00000001400DD730(g->version,u->classId);if(!row||row->sub<0)return 2;auto path=Path(u);if(!path)return 2;if(NewSubtile(path)){const int x=X(u),y=Y(u);D2MissileStrc params={};params.flags=0x21;params.owner=owner;params.x=x;params.y=y;params.skill=SkillId(u);params.level=Level(u);params.castId=u->context;params.missile=row->sub;params.targetX=x;params.targetY=y;auto child=Create(g,&params);if(child)SetStep(child,Step(u));}return sub_00000001403F17D0(g,u);}
