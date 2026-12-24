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
struct PointU_140244D00{unsigned x,y;};struct PointI_140244D00{int x,y;};struct Mover_140225230;
void sub_0000000140244D00(PointU_140244D00,PointU_140244D00,PointI_140244D00*,unsigned*); // 0x140244D00
void sub_0000000140225230(Mover_140225230*,float); // 0x140225230
__forceinline void Direction(Path*p,int x,int y){PointU_140244D00 from;memcpy(&from,p,sizeof(from));PointU_140244D00 to{(static_cast<unsigned>(x)<<16)+0x8000u,(static_cast<unsigned>(y)<<16)+0x8000u};PointI_140244D00 step;unsigned direction;sub_0000000140244D00(from,to,&step,&direction);sub_0000000140225230(reinterpret_cast<Mover_140225230*>(p),static_cast<float>(static_cast<unsigned char>(direction)));}
struct Unit_14006C8A0;struct Room_14006C8A0;
Room_14006C8A0*sub_000000014006C8A0(Unit_14006C8A0*); // 0x14006C8A0
struct Object_14024EE60;int sub_000000014024EE60(Object_14024EE60*,int); // 0x14024EE60
// Existing matched next-animation-event slot lookup, current replaces classic fixed-six frame guard.
int sub_000000014023CB60(Unit*); // 0x14023CB60
void sub_00000001400F0180(int,void*,void*,void*,bool); // 0x1400F0180
int sub_000000014023BB60(Unit*); // 0x14023BB60
struct Unit_140237D10;struct Link_140237D10;
void sub_0000000140237D10(Unit_140237D10*,Link_140237D10*); // 0x140237D10
struct Sound{int id,other;};extern Sound g_hitSounds[14]; // 0x1418F8250
// iblis: differs source direction sound firstfield/8B stride, same actual table.
struct Find{Unit*first;unsigned best;Unit*second;unsigned argA,argB;int count;};
struct Object_00000001401819F0;struct Item_00000001401819F0;
int sub_00000001401819F0(Object_00000001401819F0*,Item_00000001401819F0*); // 0x1401819F0
void sub_0000000140181660(Unit*,int,int,int,int,int(*)(Object_00000001401819F0*,Item_00000001401819F0*),Find*,int); // 0x140181660
// iblis: differs Same actual public ScanArea eight-slot ABI; typed40B Find context and two-pointer callback1B8EC0 are independently proven by full ordinary primarySkills1027 and matched callback. Older Search callback private projection differs; physical int flags retained. DECLARATION ONLY; no protected implementation inspected/reconstructed/included/executed.
Unit*sub_0000000140067470(int,int); // 0x140067470
// Protected CUNIT_FindClientUnit ordinary publicAPI declarationONLY, actual twoGUID/type slots retained.
__forceinline Unit*Scan(Unit*u,int x,int y,int range,unsigned flags,unsigned guid,int*out){Find f={nullptr,~0u,nullptr,guid,guid,0};if(!flags)flags=0x583;sub_0000000140181660(u,x,y,range,flags|0xA280,sub_00000001401819F0,&f,0);if(!f.first)f.first=f.second;if(out)*out=f.count;return f.first;}
// Full primary Skills.cpp2469, validatedDo39; current event-frame guard, actorflag and chosen-target publication retained.
// 0x14018D470
int sub_000000014018D470(Unit*u,int unusedId,int unusedLevel){auto target=reinterpret_cast<Unit*>(sub_000000014006C8A0(reinterpret_cast<Unit_14006C8A0*>(u)));D2_ASSERT(u);D2_ASSERT(u->type!=5);auto path=u->path;int frame=(u->sequence?u->seqFrame:u->frame)>>8;int next=sub_000000014024EE60(reinterpret_cast<Object_14024EE60*>(u),frame);if(frame<next){unsigned hit=static_cast<unsigned>(sub_000000014023CB60(u))&15;D2_ASSERT(hit<14);sub_00000001400F0180(g_hitSounds[hit].id,u,reinterpret_cast<void*>(4),nullptr,false);}else{u->flags|=0x40;int range=sub_000000014023BB60(u);target=Scan(u,0,0,range+4,0x100003,Guid(target),nullptr);if(target)sub_0000000140237D10(reinterpret_cast<Unit_140237D10*>(u),reinterpret_cast<Link_140237D10*>(target));}if(target&&path){int y=Y(target),x=X(target);Direction(path,x,y);}return 1;}
