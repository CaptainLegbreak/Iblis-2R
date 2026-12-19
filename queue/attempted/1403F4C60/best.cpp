// Actual source identity fixedMissileSrvDo table14164D980 slots20/21, Codex005AF540/005AF590.
#include "D2Assert.h"
struct D2GameStrc{char gap[0x106];unsigned char version;};
struct MissileData{char gap[0xc];short skill,level,totalFrames;char gap12[2];float currentFrame;};
struct DynamicPath{unsigned short unused,x,unused4,y;char gap08[0x40];unsigned flags;};
struct StaticPath{char gap[0x10];int x,y;};
struct D2UnitStrc{int type,classId,id,mode;MissileData* missileData;char gap18[0x20];union{DynamicPath* path;StaticPath* staticPath;};char gap40[0xa8];int ownerType,ownerId;char gapF0[0x34];unsigned flags,flagsEx,context;};
struct Record_1400DD730{char gap[0x3a];short subMissile;char gap3c[0x20];int param0;};
Record_1400DD730* sub_00000001400DD730(unsigned char,int); // 0x00000001400DD730
// iblis: differs same missile table record prefix exposing actual subMissile3A.
D2UnitStrc* sub_00000001403772D0(D2GameStrc*,int,int); // 0x00000001403772D0
int sub_00000001403F17D0(D2GameStrc*,D2UnitStrc*); // 0x00000001403F17D0
// iblis: differs full93847collision463100/currentbasic1 proves actualtwoarg intresult.
// Actual source-identified MISSMODE_SrvDmgHitHandler opaque gameplay role, four physical arguments proven completecallerflow.
// iblis: differs same known CreateMissile signature with typed gameplay pointers; actual current added context fifthslot retained.
inline int ClassId(D2UnitStrc*u){if(!u)return -1;return u->classId;}
inline D2UnitStrc* SUNIT_GetOwner(D2GameStrc*g,D2UnitStrc*u){if(!u)return nullptr;if(!(u->flagsEx&0x400))return nullptr;return sub_00000001403772D0(g,u->ownerType,u->ownerId);}
inline DynamicPath* UnitPath(D2UnitStrc*u){D2_ASSERT(u);D2_ASSERT(u->type!=5);return u->path;}
inline bool PATH_HasEnteredNewSubtile(DynamicPath*p){return p&&(p->flags&8);}
inline int GetX(D2UnitStrc*u){D2_ASSERT(u);switch(u->type){case 2:case 4:case 5:return u->staticPath->x;default:if(u->path)return u->path->x;return 0;}}
inline int GetY(D2UnitStrc*u){D2_ASSERT(u);switch(u->type){case 2:case 4:case 5:return u->staticPath->y;default:if(u->path)return u->path->y;return 0;}}
inline int MISSILE_GetSkill(D2UnitStrc*u){if(u&&u->type==3&&u->missileData)return u->missileData->skill;return 0;}
inline int MISSILE_GetLevel(D2UnitStrc*u){auto data=(u&&u->type==3)?u->missileData:nullptr;if(!data)return 0;return data->level;}

extern "C" float __cdecl ceilf(float); // 0x00000001415A72F8
int sub_000000014027DA70(D2UnitStrc*); // 0x000000014027DA70
int sub_000000014027DAD0(D2UnitStrc*); // 0x000000014027DAD0
struct MissileParams{unsigned flags;D2UnitStrc*owner;D2UnitStrc*origin;D2UnitStrc*target;int missileId,x,y,targetX,targetY,gfx,velocity,skillId,skillLevel,loops;char gap48[0x20];int castId;char gap6c[0x2c];};
static_assert(sizeof(MissileParams)==0x98,"actual parameter extent");
D2UnitStrc* sub_0000000140407790(D2GameStrc*,MissileParams*); // 0x0000000140407790
// iblis: differs same actual typed gameplay pointer ABI of canonical MissileParams/Unit view.
inline int Remaining(D2UnitStrc*u){auto data=(u&&u->type==3)?u->missileData:nullptr;if(!data)return 0;return data->totalFrames-(int)ceilf(data->currentFrame/40.0f);}
// non-original: physical nullable member-view models current optional missile-target fields30/34 using defined unsigned-address arithmetic.
inline int* TargetField(D2UnitStrc*u,unsigned offset){if(!u||u->type!=3)return nullptr;auto data=u->missileData;if(!data)return nullptr;return reinterpret_cast<int*>(reinterpret_cast<unsigned long long>(data)+offset);}
inline int TargetX(D2UnitStrc*u){auto p=TargetField(u,0x30);if(!p)return 0;return *p;}
inline int TargetY(D2UnitStrc*u){auto p=TargetField(u,0x34);if(!p)return 0;return *p;}
inline void SetTargetX(D2UnitStrc*u,int x){auto p=TargetField(u,0x30);if(p)*p=x;}
inline void SetTargetY(D2UnitStrc*u,int y){auto p=TargetField(u,0x34);if(p)*p=y;}
// 0x00000001403F4C60
int sub_00000001403F4C60(D2GameStrc*g,D2UnitStrc*u){
 auto rec=sub_00000001400DD730(g->version,ClassId(u));
 if(!rec||!rec->subMissile)return 2;
 auto path=UnitPath(u);if(!path)return 2;
 int x=GetX(u);int y=GetY(u);
 if(Remaining(u)<2){int dx=sub_000000014027DA70(u)-x;int dy=sub_000000014027DAD0(u)-y;SetTargetX(u,-dy);SetTargetY(u,dx);}
 if(PATH_HasEnteredNewSubtile(path)){
  MissileParams params={};params.flags=11;params.owner=SUNIT_GetOwner(g,u);params.x=x;params.y=y;params.skillId=MISSILE_GetSkill(u);params.skillLevel=MISSILE_GetLevel(u);params.castId=u->context;params.loops=rec->param0;params.missileId=rec->subMissile;params.targetX=TargetX(u);params.targetY=TargetY(u);sub_0000000140407790(g,&params);params.targetX=-TargetX(u);params.targetY=-TargetY(u);sub_0000000140407790(g,&params);
 }
 return sub_00000001403F17D0(g,u);
}
