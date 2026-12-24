#include "D2Assert.h"
// Source-proved modern projections; ordinary external APIs remain opaque.
struct Unit;struct Room;struct Grid{int x,y,width,height;char gap10[0x10];unsigned short*cells;};struct Room{Room**adjacent;char gap8[0x30];Grid*grid;unsigned count;char gap44[0x3C];int x,y,width,height;};
struct Point{int x,y;};struct PointU_140244D00{unsigned x,y;};struct PointI_140244D00{int x,y;};struct WordPoint{unsigned short x,y;};
struct Path{PointU_140244D00 position;char gap8[0x18];Room*room;char gap28[0xC];unsigned field34;};
struct Motion{int flags,ax,ay,az,bx,by,bz;};struct Gfx{char prefix[0x448];Motion*motion;};
struct SkillRecord{short id;};struct Skill{SkillRecord*record;Skill*next;int mode;unsigned flags;int cached18,cached1C,counter20,param1,param2,param3,param4;unsigned short auxiliary34,reserved36;int level,bonus,quantity,owner,charges,exclude;};struct Skills{Skill*first,*left,*right,*used;};
struct Unit{unsigned type;int cls,id,mode;char gap10[0x28];Path*path;char gap40[0x38];Gfx*gfx;char gap80[0x80];Skills*skills;char gap108[0x1C];unsigned flags124;char gap128[4];int owner;char gap130[0x48];unsigned cachedType;int cachedClass,width,height;char gap188[0x35];unsigned char version;};
struct Record_1401B7560{char prefix[0x140];short missileA,missileB;char gap144[0x28];unsigned clientCalc0;char gap170[0x20];unsigned calc0;};
Record_1401B7560*sub_0000000140067390(unsigned char,int); // 0x140067390
// iblis: differs same actual Skills record projection, consumed fields corroborated exactSkills752 schema.
struct Object_1401B5340;
int sub_000000014028D240(unsigned char,Object_1401B5340*,int,int,int); // 0x14028D240
struct Tables{char prefix[0x1160];int missiles;};struct Slot{Tables*t;void*unused;};
extern Slot g_aDataTables[]; // 0x141D259C0
// iblis: differs same actual16B slots; current caller consumes lowDWORD missilecount1160.
inline unsigned char Version(Unit*u){if(!u)return 0;return u->version;}
__forceinline Tables*GetTables(unsigned char v){D2_ASSERT(v>=1&&v<=3);return g_aDataTables[v].t;}
inline Skill*Used(Unit*u){D2_ASSERT(u);auto list=u->skills;if(!list)return nullptr;return list->used;}
// The typed Path.position is fixed16 at0; static-path int coordinates are10/14 and therefore use a separate prefix view.
struct StaticPathView{char prefix[0x10];int x,y;};
inline int ClientX(Unit*u){switch(u->type){case 2:case 4:case 5:return reinterpret_cast<StaticPathView*>(u->path)->x;default:if(u->path)return static_cast<unsigned short>(u->path->position.x>>16);return 0;}}
inline int ClientY(Unit*u){switch(u->type){case 2:case 4:case 5:return reinterpret_cast<StaticPathView*>(u->path)->y;default:if(u->path)return static_cast<unsigned short>(u->path->position.y>>16);return 0;}}

struct Record_1400C5F30{char prefix[0xBC];unsigned rangeCalc;};
Record_1400C5F30*sub_00000001400C5F30(unsigned char,int); // 0x1400C5F30
// iblis: differs same actual Missiles-record BC Range expression code, proved exactMissilesloader schema.
int sub_00000001401B4790(Unit*,int); // 0x1401B4790
// Source-known client missile selection API.
void sub_00000001402516B0(Unit*,int*,int*); // 0x1402516B0
// Source-known Monsters_GetChainDirectionDelta.
Unit*sub_0000000140180C50(Unit*,int,int,int,int); // 0x140180C50
// iblis: differs actual public CreateMissileToTarget returnsUnit*; old matched caller ignored RAX and declaredvoid.
int sub_000000014028D750(unsigned char,Unit*,Unit*,unsigned,int,int); // 0x14028D750
// Source-known MISSILE_EvaluateMissileFormula plus leading dataset, allsix current inputs.
struct Clock{char prefix[0x18];float delta;};extern Clock*g_clock; // 0x141D22448
void sub_00000001400B2710(Unit*,float); // 0x1400B2710
// Source-known actual motion update with explicit modern clock delta, no implementation reconstructed.
static inline int GetOwnerGUID(Unit*u){if(!u)return -1;return u->owner;}
inline Motion*GetMotion(Unit*u){auto gfx=u->gfx;return gfx?gfx->motion:nullptr;}
inline void SetMotionA(Unit*u,int x,int y,int z){auto m=GetMotion(u);if(m){m->ax=x<<11;m->ay=y<<11;m->az=z<<11;}}
inline void SetMotionB(Unit*u,int x,int y,int z,int shift){auto m=GetMotion(u);if(m){if(shift){m->bx=x<<11;m->by=y<<11;m->bz=z<<11;}else{m->bx=x;m->by=y;m->bz=z;}}}
inline void ToClient(int*x,int*y){int old=*x;*x=(*x-*y)<<4;*y=(old+*y)<<3;}
// Complete primary SkillDesc1351 DirectionMissile, modern Range is expression BC rather than old constant word.
// 0x1401B8F10
int sub_00000001401B8F10(Unit*u,int id,int level){auto version=Version(u);auto row=sub_0000000140067390(version,id);if(!row)return 0;int missile=sub_00000001401B4790(u,id);if(missile<0||missile>=GetTables(version)->missiles)return 0;auto missileRow=sub_00000001400C5F30(version,missile);if(!missileRow)return 0;int outX=0,outY=0;sub_00000001402516B0(u,&outX,&outY);const int dx=outX,dy=outY;if(!dx&&!dy)return 0;auto created=sub_0000000140180C50(u,missile,id,level,GetOwnerGUID(u));if(!created)return 0;int range=sub_000000014028D750(version,created,u,missileRow->rangeCalc,missile,level);if(range<1)range=1;int speed=sub_000000014028D240(version,reinterpret_cast<Object_1401B5340*>(u),row->clientCalc0,id,level);int sx=-(range*dx),sy=-(range*dy);ToClient(&sx,&sy);int vx=dx,vy=dy;ToClient(&vx,&vy);SetMotionA(created,sx,sy,speed*range);SetMotionB(created,vx,vy,-speed,1);sub_00000001400B2710(created,g_clock->delta);return 1;}


