// iblis: std:c++17
// Actual source identity fixedMissileSrvDo table14164D980 slots20/21, Codex005AF540/005AF590.
#include "D2Assert.h"
struct D2GameStrc{char gap[0x106];unsigned char version;};
struct MissileData{char gap[0xc];short skill,level,totalFrames;char gap12[2];float currentFrame;};
struct DynamicPath{unsigned short unused,x,unused4,y;char gap08[0x40];unsigned flags;};
struct StaticPath{char gap[0x10];int x,y;};
struct D2UnitStrc{int type,classId,id,mode;MissileData* missileData;char gap18[0x20];union{DynamicPath* path;StaticPath* staticPath;};char gap40[0xa8];int ownerType,ownerId;char gapF0[0x34];unsigned flags,flagsEx,context;};
struct Record_1400C5F30{char gap[0x3a];short subMissile;};
Record_1400C5F30* sub_00000001400C5F30(unsigned char,int); // 0x00000001400C5F30
// iblis: differs same missile table record prefix exposing actual subMissile3A.
D2UnitStrc* sub_000000014032BC80(D2GameStrc*,int,int); // 0x000000014032BC80
int sub_0000000140399200(D2GameStrc*,D2UnitStrc*); // 0x0000000140399200
// iblis: differs full93847collision463100/currentbasic1 proves actualtwoarg intresult.
void sub_00000001403AC520(D2GameStrc*,D2UnitStrc*,D2UnitStrc*,int); // 0x00000001403AC520
// Actual source-identified MISSMODE_SrvDmgHitHandler opaque gameplay role, four physical arguments proven completecallerflow.
struct Coord_140246710{unsigned short x,y;};
struct D2DynamicPathStrc;
union Carrier{void* unused;Coord_140246710 point;};
struct D2ActiveRoomStrc;
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc*); // 0x0000000140237CA0
int sub_0000000140246710(D2DynamicPathStrc*,D2ActiveRoomStrc*,Coord_140246710); // 0x0000000140246710
namespace MissileOwner {static __declspec(noinline) void Place(void*,D2UnitStrc*,D2UnitStrc*);}
D2UnitStrc* sub_0000000140363CE0(D2GameStrc*,D2UnitStrc*,int,int,int,int,int,int); // 0x0000000140363CE0
// iblis: differs same known CreateMissile signature with typed gameplay pointers; actual current added context fifthslot retained.
inline unsigned ClassId(D2UnitStrc*u){if(!u)return -1;return u->classId;}
inline D2UnitStrc* SUNIT_GetOwner(D2GameStrc*g,D2UnitStrc*u){if(!u)return nullptr;if(!(u->flagsEx&0x400))return nullptr;return sub_000000014032BC80(g,u->ownerType,u->ownerId);}
inline int SUNIT_IsDead(D2UnitStrc*u){if(!u)return true;if(u->flags&0x10000)return true;switch(u->type){case 0:return u->mode==0||u->mode==17;case 1:return u->mode==0||u->mode==12;default:if(u->flagsEx&0x4000000)return 1;return 0;}}
inline void MISSILE_SetCurrentFrame(D2UnitStrc*u,int frame){if(u&&u->type==3&&u->missileData)u->missileData->currentFrame=(float)frame*40.0f;}
// nullptr: Place never reads it before it stores the point there, and what the original passes is not known.
inline void MISSMODE_PlacePathAtOwner(D2GameStrc*g,D2UnitStrc*u){auto owner=SUNIT_GetOwner(g,u);MissileOwner::Place(nullptr,u,owner);}
inline DynamicPath* UnitPath(D2UnitStrc*u){D2_ASSERT(u);D2_ASSERT(u->type!=5);return u->path;}
inline int PATH_HasEnteredNewSubtile(DynamicPath*p){if(!p)return 0;return p->flags&8;}
inline int GetX(D2UnitStrc*u){D2_ASSERT(u);switch(u->type){case 2:case 4:case 5:return u->staticPath->x;default:if(u->path)return u->path->x;return 0;}}
inline int GetY(D2UnitStrc*u){D2_ASSERT(u);switch(u->type){case 2:case 4:case 5:return u->staticPath->y;default:if(u->path)return u->path->y;return 0;}}
inline int MISSILE_GetSkill(D2UnitStrc*u){if(!u||u->type!=3)return 0;auto d=u->missileData;if(!d)return 0;return d->skill;}
inline int MISSILE_GetLevel(D2UnitStrc*u){if(!u||u->type!=3)return 0;auto d=u->missileData;if(!d)return 0;return d->level;}
inline int BladeCreeper(D2GameStrc*g,D2UnitStrc*u){auto owner=SUNIT_GetOwner(g,u);if(!owner||SUNIT_IsDead(owner)){sub_00000001403AC520(g,u,nullptr,1);return 2;}MISSMODE_PlacePathAtOwner(g,u);MISSILE_SetCurrentFrame(u,10);sub_0000000140399200(g,u);return 1;}

// Its body in view (non-original): the link knew which registers it leaves alone. The unread first argument is the slot that takes the point.
// 0x000000014039C1E0
void MissileOwner::Place(void* pUnused,D2UnitStrc*u,D2UnitStrc*target){D2_ASSERT(u);D2_ASSERT(u->type!=5);if(!target)return;auto path=u->path;if(!path)return;if(!UNITS_GetRoom(target))return;int y=GetY(target);int x=GetX(target);auto room=UNITS_GetRoom(target);reinterpret_cast<Carrier&>(pUnused).point.x=(unsigned short)x;reinterpret_cast<Carrier&>(pUnused).point.y=(unsigned short)y;if(sub_0000000140246710(reinterpret_cast<D2DynamicPathStrc*>(path),room,reinterpret_cast<Carrier&>(pUnused).point))*(int*)((char*)path+0x34)=0;}
// 0x000000014039C410
int sub_000000014039C410(D2GameStrc*g,D2UnitStrc*u){auto rec=sub_00000001400C5F30(g->version,ClassId(u));if(!rec)return 2;if(rec->subMissile&&PATH_HasEnteredNewSubtile(UnitPath(u))){sub_0000000140363CE0(g,SUNIT_GetOwner(g,u),MISSILE_GetSkill(u),MISSILE_GetLevel(u),u->context,rec->subMissile,GetX(u),GetY(u));}return BladeCreeper(g,u);}
