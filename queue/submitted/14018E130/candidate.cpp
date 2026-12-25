#include "D2Assert.h"
// Full primary SkillBar225/627; modern local caches and80B Skill fields corroborated current callers/AddSkill.
struct Unit;struct D2ActiveRoomStrc;
struct Path{unsigned short r0,x,r4,y;char gap8[8];int staticX,staticY;char gap18[8];D2ActiveRoomStrc*room;};
struct Record_1401B7560{short id;char gap2[0x23];unsigned char flagsTown;};
struct Skill{Record_1401B7560*record;Skill*next;int mode;unsigned flags;int cachedX18,cachedY1C,counter20,param1,param2,param3,param4;bool auxiliary34,reserved36;int level,bonus,quantity,owner,charges,exclude;};
static_assert(sizeof(Skill)==80,"actual shared Skill80");
struct Skills{Skill*first,*left,*right,*used;};
struct Unit{unsigned type;int cls,id,mode;char gap10[0x28];Path*path;char gap40[0x79];unsigned char savedPosition;char gapBA[0x1A];unsigned short savedX,savedY;char gapD8[0x28];Skills*skills;char gap108[0x70];unsigned cachedType;int cachedClass,width,height;char gap188[0x35];unsigned char version;};
struct Level{char prefix[0x1F8];int id;};struct DrlgRoom{char prefix[0x90];Level*level;};struct D2ActiveRoomStrc{char prefix[0x18];DrlgRoom*drlg;};
struct Point{int x,y;};
Record_1401B7560*sub_0000000140067390(unsigned char,int); // 0x140067390
Unit* sub_000000014006B290(int); // 0x14006B290
// Source-known unchanged CUNIT local-player API OPAQUE, protected body never inspected/reconstructed.
extern int g_PlayerIndex; // 0x141DD2314
struct Unit_14006C8A0;struct Room_14006C8A0;
Room_14006C8A0*sub_000000014006C8A0(Unit_14006C8A0*); // 0x14006C8A0
// Canonical opaque API retained, actual Unit result prefix independently verified1B7730.
D2ActiveRoomStrc*UNITS_GetRoom(Unit*); // 0x140237CA0
// iblis: differs same actual Unit identity.
// Not in the original source: noalias, for the callee below. It tells the compiler what the link knew from its body.
__declspec(noalias) int sub_0000000140180A70(Unit*,int*,int*); // 0x140180A70
// iblis: differs same actual Unit identity.
void sub_0000000140185220(Unit*); // 0x140185220
// Source-known AttachMoveSkillEndList, keptopaque.
int PATH_GetUnitCollisionPattern(Unit*); // 0x140226030
// Source-known collisionpattern API keptopaque.
D2ActiveRoomStrc*COLLISION_GetRoomBySubTileCoordinates(D2ActiveRoomStrc*,int,int); // 0x140255D60
void COLLISION_SetMaskWithPattern(D2ActiveRoomStrc*,int,int,int,unsigned); // 0x140264740
// iblis: differs same actual Room identity and allfive pattern-mask inputs.
inline Unit*Target(Unit*u){return reinterpret_cast<Unit*>(sub_000000014006C8A0(reinterpret_cast<Unit_14006C8A0*>(u)));}
inline unsigned char Version(Unit*u){if(!u)return 0;return u->version;}
inline Skill*Used(Unit*u){D2_ASSERT(u);auto list=u->skills;if(!list)return nullptr;return list->used;}
inline Skill*Highest(Unit*u,int id){D2_ASSERT(u);auto list=u->skills;if(!list)return nullptr;Skill*best=nullptr;for(auto s=list->first;s;s=s->next){if(s->record->id==id&&!s->exclude&&(!best||s->owner==-1||(best->owner!=-1&&s->level>best->level)))best=s;}return best;}
inline int X(Unit*u){switch(u->type){case 2:case 4:case 5:return u->path->staticX;default:if(u->path)return u->path->x;return 0;}}
inline int Y(Unit*u){switch(u->type){case 2:case 4:case 5:return u->path->staticY;default:if(u->path)return u->path->y;return 0;}}
inline int Town(D2ActiveRoomStrc*r){if(r){switch(r->drlg->level->id){case 1:case 40:case 75:case 103:case 109:return 1;}}return 0;}
int sub_0000000140237600(Unit*); // 0x140237600
int sub_00000001402376B0(Unit*); // 0x1402376B0
// Source-known actual sizeX/sizeY APIs, no bodies reconstructed.
struct Room;
struct Coord;
Room* COLLISION_GetFreeCoordinatesImpl(Room*, Coord*, Coord*, int, unsigned int, unsigned int, int, int, int); // 0x140265040
// Source-known complete freecoordinate implementation role, allnine modernslots.
// Not in the original source: noalias, for the callee below. It tells the compiler what the link knew from its body.
__declspec(noalias) int sub_000000014018DD60(Unit*,int,int,int*,int*); // 0x14018DD60
// Source-known AdjustTargetPosition role, actual modern unit-first fiveargs.
// 0x14018E130
int sub_000000014018E130(Unit*u,int id,int level){auto skill=Used(u);if(!skill)return 0;if(u==sub_000000014006B290(g_PlayerIndex)){if(skill->record->id==id&&(skill->flags&1))return 0;}
 const bool monster=u->type==1;skill->auxiliary34=0;int x,y;
 if(monster){if(u->savedPosition){skill->cachedX18=u->savedX;skill->cachedY1C=u->savedY;}else{skill->cachedX18=X(u);skill->cachedY1C=Y(u);}if(!sub_0000000140180A70(u,&x,&y))return 0;Point point={x,y};if(u->cachedType!=u->type||u->cachedClass!=u->cls){u->cachedType=u->type;u->cachedClass=u->cls;u->width=sub_0000000140237600(u);u->height=sub_00000001402376B0(u);}const int width=u->width;auto sourceRoom=UNITS_GetRoom(u);if(!reinterpret_cast<D2ActiveRoomStrc*>(COLLISION_GetFreeCoordinatesImpl(reinterpret_cast<Room*>(sourceRoom), reinterpret_cast<Coord*>(&point), nullptr, width, 0x3C01, 0x3C01, 0, 50, 1)))return 0;x=point.x;y=point.y;}
 else{if(!sub_0000000140180A70(u,&x,&y))return 0;auto record=sub_0000000140067390(Version(u),id);if(!record)return 0;auto room=UNITS_GetRoom(u);if(!room)return 0;room=COLLISION_GetRoomBySubTileCoordinates(room,x,y);if(!room)return 0;if(!(record->flagsTown&1)&&Town(room))return 0;if(!sub_000000014018DD60(u,id,level,&x,&y))return 0;}
 auto t2_61 = UNITS_GetRoom(u);
auto room=COLLISION_GetRoomBySubTileCoordinates(t2_61,x,y);COLLISION_SetMaskWithPattern(room,x,y,PATH_GetUnitCollisionPattern(u),0x80);skill->param1=x;skill->param2=y;if(monster){auto target=Target(u);if(target){skill->param3=target->type;skill->param4=target->id;}}skill->flags=0x1080;sub_0000000140185220(u);return 1;}

