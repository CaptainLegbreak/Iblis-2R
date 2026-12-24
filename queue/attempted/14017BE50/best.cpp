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
Room* Lookup(Room*,int,int); // 0x140255D60
// iblis: differs same actual Room with known collision-grid pointer38 as submitted29DA80 opaque room identity.
void Cross(Room*,int,int,unsigned); // 0x140264E10
// iblis: differs same actual Room prefix alias as independently exact cross-cell set.
struct Rect{int left,top,right,bottom;Rect(int x,int y,int width,int height){left=x-(width>>1);right=left+width-1;top=y-(height>>1);bottom=top+height-1;}};
// non-original geometric value constructor over the same actual four bounds, no extra storage/uses; models actual CreateBoundingBox helper.
void SetRect(Room*,Rect*,int); // 0x1402638A0
// iblis: differs same actual Room and four-int rectangle physical views as canonical Room_140263330/Rect_140264910; nonconst canonical pointer retained.
// Full ordinary recursive rectangle set role from primaryCollisn1091/1116, opaque ABI unchanged.
__forceinline void Cell(Room*r,int x,int y,unsigned mask){r=Lookup(r,x,y);if(r){auto grid=r->grid;if(grid&&grid->cells){x-=grid->x;y-=grid->y;y*=grid->width;grid->cells[(long long)y+x]|=static_cast<unsigned short>(mask);}}}
inline void Big(Room*r,int x,int y,int mask){Rect bounds(x,y,3,3);SetRect(r,&bounds,mask);}
inline void COLLISION_SetMaskWithPattern(Room*r,int x,int y,int pattern,int mask){switch(pattern){case 0:return;case 1:Cross(r,x,y,mask);if(mask)Cell(r,x,y,0x1000);break;case 2:Big(r,x,y,mask);if(mask)Cross(r,x,y,0x1000);break;case 3:Cross(r,x,y,mask);if(mask)Cell(r,x,y,0x2000);break;case 4:Big(r,x,y,mask);if(mask)Cross(r,x,y,0x2000);break;case 5:Cross(r,x,y,mask);break;}}

void sub_0000000140238090(Unit*); // 0x140238090
// Source-known ordinary SetAnimStartFrame.
char*Events(); // 0x140244490
void Notify(char*,const Unit*const*); // 0x14006E4A0
// iblis: differs source-proved8B Unit event tuple for manager148, same generic signal API independently exact1FE840/200D50.
struct Level{char prefix[0x1F8];int id;};struct DrlgRoom{char prefix[0x90];Level*level;};
struct RoomLevelView{char prefix[0x18];DrlgRoom*drlg;};
Room*UNITS_GetRoom(Unit*); // 0x140237CA0
// iblis: differs same actual Unit/Room physical identities.
unsigned char sub_0000000140212520(unsigned char,int); // 0x140212520
// Actual dataset-first ActForLevelId API, known full Drlg source.
Unit*sub_0000000140111270(Unit*,int,int,int,int,int,int,int,int); // 0x140111270
// Source-known owner-missile request role; current nine live slots include actual ownerGUID and two zero flags.
int sub_0000000140237600(Unit*); // 0x140237600
int sub_00000001402376B0(Unit*); // 0x1402376B0
Room*sub_0000000140265040(Room*,Point*,Point*,int,unsigned,unsigned,int,int,int); // 0x140265040
// Full source-known freecoordinate9slot contract.
int sub_0000000140246940(Path*,Room*,WordPoint); // 0x140246940
// Source-known modern teleport core, observed path/room/packed-word goal three-input boundary; result unused here.
inline int LevelId(Room*r){return r?reinterpret_cast<RoomLevelView*>(r)->drlg->level->id:0;}
// Complete primary GfxUtil965 SkillStartPlace, with actual modern Unit event and packed-position core.
// 0x14017BE50
int sub_000000014017BE50(Unit*u,int id,int level){auto version=Version(u);auto row=sub_0000000140067390(version,id);if(!row)return 0;sub_0000000140238090(u);Unit*event=u;Notify(Events()+0x148,&event);if(u)u->flags124|=0xE;
 int missile=row->missileA;if(missile>0&&missile<GetTables(version)->missiles){if(sub_0000000140212520(version,LevelId(UNITS_GetRoom(u)))==1&&row->missileB>0&&row->missileB<GetTables(version)->missiles)missile=row->missileB;int owner=u?u->owner:-1;sub_0000000140111270(u,missile,ClientX(u),ClientY(u),id,level,owner,0,0);}
 Point coords{ClientX(u),ClientY(u)};if(u->cachedType!=u->type||u->cachedClass!=u->cls){u->cachedType=u->type;u->cachedClass=u->cls;u->width=sub_0000000140237600(u);u->height=sub_00000001402376B0(u);}const int size=u->width;auto room=sub_0000000140265040(UNITS_GetRoom(u),&coords,nullptr,size,0x1C09,0x1C09,1,50,1);if(!room)return 0;D2_ASSERT(u->type!=5);auto path=u->path;if(!path)return 0;WordPoint goal{static_cast<unsigned short>(coords.x),static_cast<unsigned short>(coords.y)};sub_0000000140246940(path,room,goal);path->field34=0;COLLISION_SetMaskWithPattern(UNITS_GetRoom(u),ClientX(u),ClientY(u),1,0x1000);return 1;}
