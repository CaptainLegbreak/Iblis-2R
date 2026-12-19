// non-original: real round-up entry placeholder (names.csv) uses identical float ABI without builtin math purity assumptions; knownceil role from independentlyexact401AE0, no body reconstructed.
// Known ordinary missile srvdo table14164D980 source group14/15/16, full Codex MissMode.cpp.
#include "D2Assert.h"
extern "C" float __cdecl sub_00000001415A72F8(float); // 0x00000001415A72F8
struct D2GameStrc{char gap[0x106];unsigned char version;};
struct MissileData{char gap[0xc];short skill,level,totalFrames;char gap12[2];float currentFrame;};
struct DynamicPath{unsigned short unused,x,unused4,y;char gap08[8];unsigned short targetX,targetY;char gap14[0x5c];void* targetUnit;};
struct StaticPath{char gap[0x10];int x,y;};
struct D2UnitStrc{int type,classId,id,mode;MissileData* missileData;char gap18[0x20];union{DynamicPath* path;StaticPath* staticPath;};char gap40[0xa8];int ownerType,ownerId;char gapF0[0x38];unsigned flagsEx,context;};
struct Record_1400DD730{char gap[0x3a];short subMissile;char gap3c[0x20];int param0,param1;};
Record_1400DD730* sub_00000001400DD730(unsigned char,int); // 0x00000001400DD730
// iblis: differs same physical missile record prefix, exposing true fields3A/5C/60 insidecanonical1CCbyteextent.
D2UnitStrc* sub_00000001403772D0(D2GameStrc*,int,int); // 0x00000001403772D0
int sub_00000001403F17D0(D2GameStrc*,D2UnitStrc*); // 0x00000001403F17D0
// iblis: differs full93847collision463100/currentbasic1 establish actualtwoarg intresult vsweakvoidlegacydecl.
inline unsigned ClassId(D2UnitStrc*u){if(!u)return (unsigned)-1;return u->classId;}
inline D2UnitStrc* SUNIT_GetOwner(D2GameStrc*g,D2UnitStrc*u){if(!u)return nullptr;if(!(u->flagsEx&0x400))return nullptr;return sub_00000001403772D0(g,u->ownerType,u->ownerId);}
inline int MISSILE_GetSkill(D2UnitStrc*u){if(u&&u->type==3&&u->missileData)return u->missileData->skill;return 0;}
inline int MISSILE_GetLevel(D2UnitStrc*u){if(u&&u->type==3&&u->missileData)return u->missileData->level;return 0;}
inline int Remaining(D2UnitStrc*u){auto data=(u&&u->type==3)?u->missileData:nullptr;if(!data)return 0;return data->totalFrames-(int)sub_00000001415A72F8(data->currentFrame/40.0f);}
// non-original: physical nullable member-view of actual optional missile target coordinates30/34; unsigned-address arithmetic retains native nullablefield test.
inline int* TargetField(D2UnitStrc*u,unsigned offset){if(!u||u->type!=3)return nullptr;auto data=u->missileData;if(!data)return nullptr;return reinterpret_cast<int*>(reinterpret_cast<unsigned long long>(data)+offset);}
inline int TargetX(D2UnitStrc*u){auto p=TargetField(u,0x30);if(!p)return 0;return *p;}
inline int TargetY(D2UnitStrc*u){auto p=TargetField(u,0x34);if(!p)return 0;return *p;}
inline void SetTargetX(D2UnitStrc*u,int x){auto p=TargetField(u,0x30);if(p)*p=x;}
inline void SetTargetY(D2UnitStrc*u,int y){auto p=TargetField(u,0x34);if(p)*p=y;}
inline int GetX(D2UnitStrc*u){D2_ASSERT(u);switch(u->type){case 2:case 4:case 5:return u->staticPath->x;default:if(u->path)return u->path->x;return 0;}}
inline int GetY(D2UnitStrc*u){D2_ASSERT(u);switch(u->type){case 2:case 4:case 5:return u->staticPath->y;default:if(u->path)return u->path->y;return 0;}}

struct MissileParams{unsigned flags;D2UnitStrc*owner;D2UnitStrc*origin;D2UnitStrc*target;int missileId,x,y,targetX,targetY,gfx,velocity,skillId,skillLevel,loops;char gap48[0x20];int castId;char gap6c[0x2c];};
static_assert(sizeof(MissileParams)==0x98,"actualparameterextent");
D2UnitStrc* sub_0000000140407790(D2GameStrc*,MissileParams*); // 0x0000000140407790
// iblis: differs same actual2arg missilecreator with typed parameterblock view/context68 retained.
extern const int OrbX[64]; // 0x000000014171C2D0
extern const int OrbY[64]; // 0x000000014171C600

// 0x00000001403F3AD0
int sub_00000001403F3AD0(D2GameStrc*g,D2UnitStrc*u){auto rec=sub_00000001400DD730(g->version,ClassId(u));if(!rec||rec->subMissile<0)return 2;auto owner=SUNIT_GetOwner(g,u);if(!owner)return 2;int period=rec->param0<1?1:rec->param0;if(Remaining(u)%period>0)return sub_00000001403F17D0(g,u);MissileParams params={};params.flags=2;params.owner=owner;params.origin=u;params.skillId=MISSILE_GetSkill(u);params.skillLevel=MISSILE_GetLevel(u);params.castId=u->context;params.missileId=rec->subMissile;unsigned index=(unsigned)TargetX(u)%64;params.targetX=OrbX[index];params.targetY=OrbY[index];SetTargetX(u,(index+rec->param1)%64);sub_0000000140407790(g,&params);return sub_00000001403F17D0(g,u);}
