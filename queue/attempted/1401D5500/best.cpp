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
struct SeqRow{char prefix[5];unsigned char event;};struct SeqBlock{SeqRow*data;int unused,frames;};
SeqBlock*sub_00000001402D4C60(Unit*); // 0x1402D4C60
// Source-known ordinary MonSeq unit record API, actual modern data pointer0/frameCountC header projection.
Unit*sub_000000014006DD30(int,int); // 0x14006DD30
// Unchanged known ordinary public CUNIT_FindClientUnit DECLARATION ONLY; no protected body work.
void*sub_00000001401D53E0(void*,int); // 0x1401D53E0
// Actual matched FindDestinationById wrapper (full primary samefile108), keptopaque, never inline protected iterator.
void sub_00000001401D5450(Unit*,Skill*,int,int); // 0x1401D5450
// Inferred ordinary extracted Charge completion helper: complete primary caller successblock +allfour actual Unit/Skill/eventFrame+1/count inputs; opaque, no body/clobber claim.
int sub_0000000140283680(Unit*,Unit*,int,int); // 0x140283680
void sub_0000000140142C20(Unit*,int,int); // 0x140142C20
struct MonRow{char gap[0x32];short base;};
MonRow*sub_000000014006CAE0(unsigned char,int); // 0x14006CAE0
// iblis: differs same real MonStats consumedBaseId32 projection.
struct Tables{char gap[0xF98];int monsters;};struct Slot{Tables*t;void*other;};extern Slot g_aDataTables[4]; // 0x141E14C40
// iblis: differs actual16Bdataset slot/MonStatsCountF98 projection.
__forceinline SeqRow*Sequence(Unit*u){auto b=sub_00000001402D4C60(u);return b?b->data:nullptr;}
__forceinline int Frames(Unit*u){auto b=sub_00000001402D4C60(u);if(b)return b->frames;return 0;}
__forceinline int EventFrame(Unit*u){auto r=Sequence(u);if(r){int n=Frames(u);for(int i=0;i<n;++i)if(!r->event)return i-1;}return 7;}
__forceinline int BaseId(Unit*u,unsigned char v){int id=u->cls;auto r=sub_000000014006CAE0(u->version,id);if(r)id=r->base;if(id>=0){D2_ASSERT(v>=1&&v<=3);if(id>=g_aDataTables[v].t->monsters)id=-1;}else id=-1;return static_cast<short>(id);}
char*Events(); // 0x14028B4C0
void Notify(char*,const bool*); // 0x1400780C0
struct FrameEvent{Unit*unit;int skill,mode,unused;bool flag;};
// Complete primary Unknown004C9D50.cpp131 plus actual local modern sequence/end-frame/event publication; all callback inputs retained.
// 0x1401D5500
int sub_00000001401D5500(Unit*u,int unusedId,int unusedLevel){auto skill=Used(u);if(!skill)return 0;unsigned flags=skill->flags;int count=15;if(Sequence(u))count=Frames(u);int event=EventFrame(u);if(static_cast<unsigned>(u->type)<=1u&&u->action==3){sub_0000000140142C20(u,u->mode,0);return 0;}Unit*target=nullptr;int type=skill->param3,guid=skill->param4;if(type!=6)target=sub_000000014006DD30(guid,type);auto record=skill->record;if(!record)return 0;auto version=u->version;if(flags&1){if(target&&sub_0000000140283680(u,target,0,0)){sub_00000001401D5450(u,skill,event+1,count);return 1;}if(flags&2){auto found=static_cast<Unit*>(sub_00000001401D53E0(u,guid));if(found&&sub_0000000140283680(u,found,0,0)){skill->param3=found->type;skill->param4=found->id;sub_00000001401D5450(u,skill,event+1,count);return 1;}skill->flags=0;if(u->type==1){int base=BaseId(u,version);if(base==436||base==441)return 1;}u->total=256;return 1;}if((u->seqFrame>>8)>=event){int fractional=static_cast<unsigned char>(u->seqFrame);u->seqFrame=fractional;u->seqCopy=fractional;u->total=static_cast<int>(static_cast<unsigned>(count)<<8);skill->flags=0x1001;}u->flags&=~0x40u;if(skill->param1<2)++skill->param1;return 1;}if((u->seqFrame>>8)<record->endFrame)return 1;skill->flags=0;skill->param3=0;skill->param4=0;u->total=static_cast<int>(static_cast<unsigned>(count-(u->seqFrame>>8))<<8);if(!target){target=static_cast<Unit*>(sub_00000001401D53E0(u,-1));if(!target)return 0;}int y=Y(target),x=X(target);D2_ASSERT(u->type!=5);auto path=u->path;if(path)Direction(path,x,y);FrameEvent value{u,skill->record->id,1,8,false};Notify(Events()+0x288,reinterpret_cast<const bool*>(&value));return 1;}
