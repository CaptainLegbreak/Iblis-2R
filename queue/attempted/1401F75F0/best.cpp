#include "D2Assert.h"
// Source-proved modern projections; ordinary external APIs remain opaque.
struct Unit;struct Room;struct Grid{int x,y,width,height;char gap10[0x10];unsigned short*cells;};struct Room{Room**adjacent;char gap8[0x30];Grid*grid;unsigned count;char gap44[0x3C];int x,y,width,height;};
struct Point{int x,y;};struct PointU_14028BD30{unsigned x,y;};struct PointI_14028BD30{int x,y;};struct WordPoint{unsigned short x,y;};
struct Path{PointU_14028BD30 position;char gap8[0x18];Room*room;char gap28[0xC];unsigned field34;};
struct Motion{int flags,ax,ay,az,bx,by,bz;};struct Gfx{char prefix[0x448];Motion*motion;};
struct SkillRecord{short id;};struct Skill{SkillRecord*record;Skill*next;int mode;unsigned flags;int cached18,cached1C,counter20,param1,param2,param3,param4;unsigned short auxiliary34,reserved36;int level,bonus,quantity,owner,charges,exclude;};struct Skills{Skill*first,*left,*right,*used;};
struct Unit{unsigned type;int cls,id,mode;char gap10[0x28];Path*path;char gap40[0x38];Gfx*gfx;char gap80[0x80];Skills*skills;char gap108[0x1C];unsigned flags124;char gap128[4];int owner;char gap130[0x48];unsigned cachedType;int cachedClass,width,height;char gap188[0x35];unsigned char version;};
struct Record_1401B7560{char prefix[0x140];short missileA,missileB;char gap144[0x28];unsigned clientCalc0;char gap170[0x20];unsigned calc0;};
Record_1401B7560*sub_000000014006CD90(unsigned char,int); // 0x14006CD90
// iblis: differs same actual Skills record projection, consumed fields corroborated exactSkills752 schema.
struct Object_1402019A0;
int sub_00000001402C1610(unsigned char,Object_1402019A0*,int,int,int); // 0x1402C1610
struct Tables{char prefix[0x1160];int missiles;};struct Slot{Tables*t;void*unused;};
extern Slot g_aDataTables[]; // 0x141E14C40
// iblis: differs same actual16B slots; current caller consumes lowDWORD missilecount1160.
inline unsigned char Version(Unit*u){if(!u)return 0;return u->version;}
__forceinline Tables*GetTables(unsigned char v){D2_ASSERT(v>=1&&v<=3);return g_aDataTables[v].t;}
inline Skill*Used(Unit*u){D2_ASSERT(u);auto list=u->skills;if(!list)return nullptr;return list->used;}
// The typed Path.position is fixed16 at0; static-path int coordinates are10/14 and therefore use a separate prefix view.
struct StaticPathView{char prefix[0x10];int x,y;};
inline int ClientX(Unit*u){switch(u->type){case 2:case 4:case 5:return reinterpret_cast<StaticPathView*>(u->path)->x;default:if(u->path)return static_cast<unsigned short>(u->path->position.x>>16);return 0;}}
inline int ClientY(Unit*u){switch(u->type){case 2:case 4:case 5:return reinterpret_cast<StaticPathView*>(u->path)->y;default:if(u->path)return static_cast<unsigned short>(u->path->position.y>>16);return 0;}}

struct Unit_140076480;struct Room_140076480;
Room_140076480*sub_0000000140076480(Unit_140076480*); // 0x140076480
// Canonical CUNIT API staysopaque, same returned Unit prefix independently exact1B7730.
int sub_0000000140282B00(Unit*); // 0x140282B00
// Source-known ExtendedMeleeRange API.
struct Scan;struct Find{Unit*first;unsigned best;Unit*second;unsigned argA,argB;int out;};static_assert(sizeof(Find)==40,"full primary Find40 naturalWin64");
int ScanFindCallback(Scan*,Unit*); // 0x1401B8EC0
// Complete primary Skills999 callback role, address-only, body not inspected/reconstructed.
void ScanArea(Unit*,int,int,int,unsigned,int(*)(Scan*,Unit*),Find*,int); // 0x1401B82C0
// Known ordinary unchanged SkillAreaScan eight-input API remains OPAQUE including protected backend.
struct PointI_14028BD30;
void sub_000000014028BD30(PointU_14028BD30,PointU_14028BD30,PointI_14028BD30*,unsigned*); // 0x14028BD30
struct Mover_14026C0B0;
void sub_000000014026C0B0(Mover_14026C0B0*,float); // 0x14026C0B0
inline Unit*Target(Unit*u){return reinterpret_cast<Unit*>(sub_0000000140076480(reinterpret_cast<Unit_140076480*>(u)));}
inline Unit*FindTarget(Unit*u,int range){Find find{nullptr,~0u,nullptr,~0u,~0u,0};ScanArea(u,0,0,range+4,0x2A283,ScanFindCallback,&find,0);return find.first?find.first:find.second;}
// Full primary Unknown004F445037 +Skills1027/105 Find wrapper and Path1875 direction source.
// 0x1401F75F0
int sub_00000001401F75F0(Unit*u,int id,int level){auto version=Version(u);auto row=sub_000000014006CD90(version,id);if(!row)return 0;auto skill=Used(u);if(!skill)return 0;int range=sub_0000000140282B00(u);auto target=Target(u);if(!target){target=FindTarget(u,range);if(!target){skill->param1=0;skill->param2=0;return 1;}}
 int value=sub_00000001402C1610(version,reinterpret_cast<Object_1402019A0*>(u),row->calc0,id,level);skill->param1=value;skill->param2=value;int y=ClientY(target),x=ClientX(target);D2_ASSERT(u->type!=5);auto path=u->path;if(path){PointU_14028BD30 to{(static_cast<unsigned>(x)<<16)+0x8000u,(static_cast<unsigned>(y)<<16)+0x8000u};PointI_14028BD30 step;unsigned direction;sub_000000014028BD30(path->position,to,&step,&direction);sub_000000014026C0B0(reinterpret_cast<Mover_14026C0B0*>(path),static_cast<float>(static_cast<unsigned char>(direction)));}skill->param3=target->type;skill->param4=target->id;return 1;}
