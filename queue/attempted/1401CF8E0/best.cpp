#include "D2Assert.h"
extern "C" void*__cdecl memcpy(void*,const void*,unsigned long long);
#pragma intrinsic(memcpy)
struct Unit;struct Skill;struct Skills{Skill*first,*left,*right,*used;};
struct Record{short id;char gap2[0x34];unsigned char endFrame;};
struct Skill{Record*record;Skill*next;int mode;unsigned flags;int cachedX,cachedY,counter,param1,param2,param3,param4;unsigned short auxiliary,unused;int level,bonus,quantity,owner,charges,exclude;};
struct Path{unsigned short r0,x,r4,y;char gap8[8];int staticX,staticY;};
struct Unit{int type,cls,id,mode;void*data;char gap18[0x20];Path*path;void*sequence;char gap48[4];int seqFrame,seqCopy;char gap54[8];int frame,frameCopy,total;char gap68[2];unsigned char action;char gap6B[0x95];Skills*skills;char gap108[0x1C];unsigned flags;char gap128[0x95];unsigned char version;};
static_assert(sizeof(Skill)==80,"actual shared Skill");
__forceinline Skill*Used(Unit*u){D2_ASSERT(u);auto list=u->skills;return list?list->used:nullptr;}
__forceinline int PathX(Path*p){D2_ASSERT(p);return p->x;}
__forceinline int PathY(Path*p){D2_ASSERT(p);return p->y;}
__forceinline int X(Unit*u){switch(u->type){case 2:case 4:case 5:return u->path->staticX;default:if(u->path)return PathX(u->path);return 0;}}
__forceinline int Y(Unit*u){switch(u->type){case 2:case 4:case 5:return u->path->staticY;default:if(u->path)return PathY(u->path);return 0;}}
__forceinline unsigned Guid(Unit*u){if(!u)return ~0u;return static_cast<unsigned>(u->id);}
struct PointU_14028BD30{unsigned x,y;};struct PointI_14028BD30{int x,y;};struct Mover_14026C0B0;
void sub_000000014028BD30(PointU_14028BD30,PointU_14028BD30,PointI_14028BD30*,unsigned*); // 0x14028BD30
void sub_000000014026C0B0(Mover_14026C0B0*,float); // 0x14026C0B0
__forceinline void Direction(Path*p,int x,int y){PointU_14028BD30 from;memcpy(&from,p,sizeof(from));PointU_14028BD30 to{(static_cast<unsigned>(x)<<16)+0x8000u,(static_cast<unsigned>(y)<<16)+0x8000u};PointI_14028BD30 step;unsigned direction;sub_000000014028BD30(from,to,&step,&direction);sub_000000014026C0B0(reinterpret_cast<Mover_14026C0B0*>(p),static_cast<float>(static_cast<unsigned char>(direction)));}
struct Unit_140076480;struct Room_140076480;
Room_140076480*sub_0000000140076480(Unit_140076480*); // 0x140076480
struct Object_140295E20;int sub_0000000140295E20(Object_140295E20*,int); // 0x140295E20
// Existing matched next-animation-event slot lookup, current replaces classic fixed-six frame guard.
int sub_0000000140283B00(Unit*); // 0x140283B00
void sub_000000014010F530(int,void*,void*,void*,bool); // 0x14010F530
int sub_0000000140282B00(Unit*); // 0x140282B00
struct Unit_14027EC60;struct Link_14027EC60;
void sub_000000014027EC60(Unit_14027EC60*,Link_14027EC60*); // 0x14027EC60
struct Sound{int id,other;};extern Sound g_hitSounds[14]; // 0x1419E72B0
// iblis: differs source direction sound firstfield/8B stride, same actual table.
struct Find{Unit*first;unsigned best;Unit*second;unsigned argA,argB;int count;};
struct Object_00000001401B8EC0;struct Item_00000001401B8EC0;
int sub_00000001401B8EC0(Object_00000001401B8EC0*,Item_00000001401B8EC0*); // 0x1401B8EC0
void sub_00000001401B82C0(Unit*,int,int,int,int,int(*)(Object_00000001401B8EC0*,Item_00000001401B8EC0*),Find*,int); // 0x1401B82C0
// iblis: differs Same actual public ScanArea eight-slot ABI; typed40B Find context and two-pointer callback1B8EC0 are independently proven by full ordinary primarySkills1027 and matched callback. Older Search callback private projection differs; physical int flags retained. DECLARATION ONLY; no protected implementation inspected/reconstructed/included/executed.
Unit*sub_000000014006DD30(int,int); // 0x14006DD30
// Protected CUNIT_FindClientUnit ordinary publicAPI declarationONLY, actual twoGUID/type slots retained.
__forceinline Unit*Scan(Unit*u,int x,int y,int range,unsigned flags,unsigned guid,int*out){Find f={nullptr,~0u,nullptr,guid,guid,0};if(!flags)flags=0x583;sub_00000001401B82C0(u,x,y,range,flags|0xA280,sub_00000001401B8EC0,&f,0);if(!f.first)f.first=f.second;if(out)*out=f.count;return f.first;}
// Full primary Skills.cpp2469, validatedDo39; current event-frame guard, actorflag and chosen-target publication retained.
// 0x1401CF8E0
int sub_00000001401CF8E0(Unit*u,int unusedId,int unusedLevel){auto target=reinterpret_cast<Unit*>(sub_0000000140076480(reinterpret_cast<Unit_140076480*>(u)));D2_ASSERT(u);D2_ASSERT(u->type!=5);auto path=u->path;int frame=(u->sequence?u->seqFrame:u->frame)>>8;int next=sub_0000000140295E20(reinterpret_cast<Object_140295E20*>(u),frame);if(frame<next){unsigned hit=static_cast<unsigned>(sub_0000000140283B00(u))&15;D2_ASSERT(hit<14);sub_000000014010F530(g_hitSounds[hit].id,u,reinterpret_cast<void*>(4),nullptr,false);}else{u->flags|=0x40;int range=sub_0000000140282B00(u);target=Scan(u,0,0,range+4,0x100003,Guid(target),nullptr);if(target)sub_000000014027EC60(reinterpret_cast<Unit_14027EC60*>(u),reinterpret_cast<Link_14027EC60*>(target));}if(target&&path){int y=Y(target),x=X(target);Direction(path,x,y);}return 1;}
