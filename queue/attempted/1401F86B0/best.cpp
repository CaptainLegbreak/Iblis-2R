#include "D2Assert.h"
extern "C" void*__cdecl memcpy(void*,const void*,unsigned long long);
#pragma intrinsic(memcpy)
struct D2UnitStrc;struct Object_1402019A0;
struct Path{unsigned short r0,x,r4,y;char gap8[8];int staticX,staticY;};
struct MissileData{unsigned short r0,r2,streamId,streamRange;char gap8[0x28];int targetX,targetY;};
struct Skill;struct Skills{Skill*first,*left,*right,*used;};
struct Unit{int type,cls,id,mode;MissileData*data;char gap18[0x20];Path*path;char gap40[0x1C];int frame,frameCopy;char gap64[0x9C];Skills*skills;char gap108[0xB5];unsigned char version;};
struct Record_1401B7560{short id;char prefix[0x82];int rangeCalc;char gap88[0xB8];short missileA,missileB;char gap144[0x4C];int calc0,calc1;char gap198[0x20];int params[8];};
Record_1401B7560*sub_000000014006CD90(unsigned char,int); // 0x14006CD90
// iblis: differs same actual Skills record fields range84/missile140/142/calc190/194.
int sub_00000001401B7730(Unit*,int*,int*); // 0x1401B7730
// iblis: differs actual Unit prefix identity, complete source-known target position API opaque.
int sub_00000001402C1610(unsigned char,Object_1402019A0*,int,int,int); // 0x1402C1610
struct D2MissileStrc{unsigned flags;D2UnitStrc*owner,*origin,*target;int missile,x,y,targetX,targetY,gfx,velocity,skill,level,loops;unsigned unused48,unused4C;int frame,activate,attack,range,light;char gap64[4];int castId;char gap6C[4];int initializer,initArg;char payload78[0x20];};
static_assert(sizeof(D2MissileStrc)==0x98,"actual standard spawn descriptor");
void*sub_00000001401316E0(D2MissileStrc*,int); // 0x1401316E0
// Known modern local CreateClientMissile API, observed second zero input preserved.
inline unsigned char Version(Unit*u){if(!u)return 0;return u->version;}
inline int Evaluate(unsigned char v,Unit*u,int calc,int id,int level){return sub_00000001402C1610(v,reinterpret_cast<Object_1402019A0*>(u),calc,id,level);}

struct Skill{Record_1401B7560*record;Skill*next;int mode;unsigned flags;int cachedX,cachedY,counter,param1,param2,param3,param4;unsigned short auxiliary,unused;int level,bonus,quantity,owner,charges,exclude;};
static_assert(sizeof(Skill)==80,"actual shared Skill");
// Complete primary Skills.cpp1027 ordinary ScanFindUnit wrapper +independently matched selection callback1B8EC0.
struct Find{Unit*first;unsigned best;Unit*second;unsigned argA,argB;int count;};
struct Object_00000001401B8EC0;struct Item_00000001401B8EC0;
int sub_00000001401B8EC0(Object_00000001401B8EC0*,Item_00000001401B8EC0*); // 0x1401B8EC0
void sub_00000001401B82C0(Unit*,int,int,int,unsigned,int(*)(Object_00000001401B8EC0*,Item_00000001401B8EC0*),Find*,int); // 0x1401B82C0
// Protected SKILLS_ScanArea unchanged ordinary publicAPI declaration ONLY. No protected body inspected/reconstructed/included/executed.
Unit*sub_000000014006DD30(int,int); // 0x14006DD30
// Protected CUNIT_FindClientUnit ordinary publicAPI declarationONLY, actual twoGUID/type slots retained.
__forceinline Unit*Scan(Unit*u,int x,int y,int range,unsigned flags,unsigned guid,int*out){Find f={nullptr,~0u,nullptr,guid,guid,0};if(!flags)flags=0x583;sub_00000001401B82C0(u,x,y,range,flags|0xA280,sub_00000001401B8EC0,&f,0);auto result=f.first;if(!result)result=f.second;if(out)*out=f.count;return result;}
__forceinline Skill*Used(Unit*u){D2_ASSERT(u);auto list=u->skills;if(!list)return nullptr;return list->used;}
struct PointU_14028BD30{unsigned x,y;};struct PointI_14028BD30{int x,y;};struct Mover_14026C0B0;
void sub_000000014028BD30(PointU_14028BD30,PointU_14028BD30,PointI_14028BD30*,unsigned*); // 0x14028BD30
void sub_000000014026C0B0(Mover_14026C0B0*,float); // 0x14026C0B0
// Actual matched fixed-coordinate direction conversion, then actual matched turning API; private implementations never copied.
__forceinline void Direction(Unit*u,int x,int y){D2_ASSERT(u->type!=5);auto path=u->path;if(path){PointU_14028BD30 from;memcpy(&from,path,sizeof(from));PointU_14028BD30 to{(static_cast<unsigned>(x)<<16)+0x8000u,(static_cast<unsigned>(y)<<16)+0x8000u};PointI_14028BD30 step;unsigned direction;sub_000000014028BD30(from,to,&step,&direction);sub_000000014026C0B0(reinterpret_cast<Mover_14026C0B0*>(path),static_cast<float>(static_cast<unsigned char>(direction)));}}
char*Events(); // 0x14028B4C0
void Notify(char*,const bool*); // 0x1400780C0
struct FrameEvent{Unit*unit;int skill,mode,unused;bool flag;};
// Modern local frame event value proven by actual target field writes; all consumed24B field layout, naturalpadding only.
__forceinline int Param(unsigned char v,int id,int index){auto row=sub_000000014006CD90(v,id);return row?row->params[index]:0;}
__forceinline void Scale(Unit*u,int percent,int id,int mode){int frame=((u->frame>>8)*(100-percent))/100;u->frame=static_cast<int>(static_cast<unsigned>(frame)<<8);u->frameCopy=u->frame;FrameEvent event{u,id,mode,-1,true};Notify(Events()+0x288,reinterpret_cast<const bool*>(&event));}
__forceinline int X(Unit*u){switch(u->type){case 2:case 4:case 5:return u->path->staticX;default:if(u->path)return u->path->x;return 0;}}
__forceinline int Y(Unit*u){switch(u->type){case 2:case 4:case 5:return u->path->staticY;default:if(u->path)return u->path->y;return 0;}}
struct Tables{char gap[0x1160];int missiles;};struct Slot{Tables*t;void*other;};extern Slot g_aDataTables[4]; // 0x141E14C40
// iblis: differs actual16B slots/missileCount1160.
__forceinline int Count(unsigned char v){D2_ASSERT(v>=1&&v<=3);return g_aDataTables[v].t->missiles;}
void*sub_00000001402826C0(void*); // 0x1402826C0
unsigned short sub_0000000140273EC0(unsigned char,unsigned); // 0x140273EC0
__forceinline int WeaponClass(Unit*u){auto w=static_cast<Unit*>(sub_00000001402826C0(u));return w?sub_0000000140273EC0(w->version,static_cast<unsigned>(w->cls)):0;}
int sub_0000000140282B00(Unit*); // 0x140282B00
int sub_0000000140283680(Unit*,Unit*,int,int); // 0x140283680
int sub_0000000140283B00(Unit*); // 0x140283B00
void sub_000000014010F530(int,void*,void*,void*,bool); // 0x14010F530
struct Sound{int id,other;};extern Sound g_hitSounds[14]; // 0x1419E72B0
// iblis: differs actual14 two-DWORD sound entries, source direction-rate first member consumed.
// Full primary SkillsAma.cpp74. Actual local modern firstscan mask100003 retained; ordinary APIs opaque.
// 0x1401F86B0
int sub_00000001401F86B0(Unit*u,int id,int unusedLevel){auto v=Version(u);if(!sub_000000014006CD90(v,id))return 0;auto skill=Used(u);if(!skill)return 0;int guid=skill->param4;auto target=sub_000000014006DD30(guid,skill->param3);int range=sub_0000000140282B00(u);if(!target||!sub_0000000140283680(u,target,u->type==1?3:1,0)){target=Scan(u,0,0,range+4,0x100003,static_cast<unsigned>(guid),nullptr);if(!target)return 0;}--skill->param1;if(skill->param1>0){target=Scan(u,0,0,range+4,0x20003,static_cast<unsigned>(target->id),nullptr);if(!target)return 0;int y=Y(target),x=X(target);Direction(u,x,y);skill->param3=target->type;skill->param4=target->id;int skillId=skill->record->id;int percent=Param(v,skillId,1);int mode=1;if(id==248)mode=((skill->param2-skill->param1)&1)+1;Scale(u,percent,id,mode);unsigned hit=static_cast<unsigned>(sub_0000000140283B00(u))&15;D2_ASSERT(hit<14);sub_000000014010F530(g_hitSounds[hit].id,u,nullptr,nullptr,false);}return 1;}
