#include "D2Assert.h"
extern "C" void*__cdecl memcpy(void*,const void*,unsigned long long);
#pragma intrinsic(memcpy)
struct D2UnitStrc;struct Object_1401B5340;
struct Path{unsigned short r0,x,r4,y;char gap8[8];int staticX,staticY;};
struct MissileData{unsigned short r0,r2,streamId,streamRange;char gap8[0x28];int targetX,targetY;};
struct Skill;struct Skills{Skill*first,*left,*right,*used;};
struct Unit{int type,cls,id,mode;MissileData*data;char gap18[0x20];Path*path;char gap40[0x1C];int frame,frameCopy;char gap64[0x9C];Skills*skills;char gap108[0xB5];unsigned char version;};
struct Record_1401B7560{short id;char prefix[0x82];int rangeCalc;char gap88[0xB8];short missileA,missileB;char gap144[0x4C];int calc0,calc1;char gap198[0x20];int params[8];};
Record_1401B7560*sub_0000000140067390(unsigned char,int); // 0x140067390
// iblis: differs same actual Skills record fields range84/missile140/142/calc190/194.
int sub_0000000140180A70(Unit*,int*,int*); // 0x140180A70
// iblis: differs actual Unit prefix identity, complete source-known target position API opaque.
int sub_000000014028D240(unsigned char,Object_1401B5340*,int,int,int); // 0x14028D240
struct D2MissileStrc{unsigned flags;D2UnitStrc*owner,*origin,*target;int missile,x,y,targetX,targetY,gfx,velocity,skill,level,loops;unsigned unused48,unused4C;int frame,activate,attack,range,light;char gap64[4];int castId;char gap6C[4];int initializer,initArg;char payload78[0x20];};
static_assert(sizeof(D2MissileStrc)==0x98,"actual standard spawn descriptor");
void*sub_0000000140110210(D2MissileStrc*,int); // 0x140110210
// Known modern local CreateClientMissile API, observed second zero input preserved.
inline unsigned char Version(Unit*u){if(!u)return 0;return u->version;}
inline int Evaluate(unsigned char v,Unit*u,int calc,int id,int level){return sub_000000014028D240(v,reinterpret_cast<Object_1401B5340*>(u),calc,id,level);}

struct Skill{Record_1401B7560*record;Skill*next;int mode;unsigned flags;int cachedX,cachedY,counter,param1,param2,param3,param4;unsigned short auxiliary,unused;int level,bonus,quantity,owner,charges,exclude;};
static_assert(sizeof(Skill)==80,"actual shared Skill");
// Complete primary Skills.cpp1027 ordinary ScanFindUnit wrapper +independently matched selection callback1B8EC0.
struct Find{Unit*first;unsigned best;Unit*second;unsigned argA,argB;int count;};
struct Object_00000001401819F0;struct Item_00000001401819F0;
int sub_00000001401819F0(Object_00000001401819F0*,Item_00000001401819F0*); // 0x1401819F0
void sub_0000000140181660(Unit*,int,int,int,unsigned,int(*)(Object_00000001401819F0*,Item_00000001401819F0*),Find*,int); // 0x140181660
// Protected SKILLS_ScanArea unchanged ordinary publicAPI declaration ONLY. No protected body inspected/reconstructed/included/executed.
Unit*sub_0000000140067470(int,int); // 0x140067470
// Protected CUNIT_FindClientUnit ordinary publicAPI declarationONLY, actual twoGUID/type slots retained.
__forceinline Unit*Scan(Unit*u,int x,int y,int range,unsigned flags,unsigned guid,int*out){Find f={nullptr,~0u,nullptr,guid,guid,0};if(!flags)flags=0x583;sub_0000000140181660(u,x,y,range,flags|0xA280,sub_00000001401819F0,&f,0);auto result=f.first;if(!result)result=f.second;if(out)*out=f.count;return result;}
__forceinline Skill*Used(Unit*u){D2_ASSERT(u);auto list=u->skills;if(!list)return nullptr;return list->used;}
struct PointU_140244D00{unsigned x,y;};struct PointI_140244D00{int x,y;};struct Mover_140225230;
void sub_0000000140244D00(PointU_140244D00,PointU_140244D00,PointI_140244D00*,unsigned*); // 0x140244D00
void sub_0000000140225230(Mover_140225230*,float); // 0x140225230
// Actual matched fixed-coordinate direction conversion, then actual matched turning API; private implementations never copied.
__forceinline void Direction(Unit*u,int x,int y){D2_ASSERT(u->type!=5);auto path=u->path;if(path){PointU_140244D00 from;memcpy(&from,path,sizeof(from));PointU_140244D00 to{(static_cast<unsigned>(x)<<16)+0x8000u,(static_cast<unsigned>(y)<<16)+0x8000u};PointI_140244D00 step;unsigned direction;sub_0000000140244D00(from,to,&step,&direction);sub_0000000140225230(reinterpret_cast<Mover_140225230*>(path),static_cast<float>(static_cast<unsigned char>(direction)));}}
char*Events(); // 0x140244490
void Notify(char*,const bool*); // 0x14006E4A0
struct FrameEvent{Unit*unit;int skill,mode,unused;bool flag;};
// Modern local frame event value proven by actual target field writes; all consumed24B field layout, naturalpadding only.
__forceinline int Param(unsigned char v,int id,int index){auto row=sub_0000000140067390(v,id);return row?row->params[index]:0;}
__forceinline void Scale(Unit*u,int percent,int id,int mode){int frame=((u->frame>>8)*(100-percent))/100;u->frame=static_cast<int>(static_cast<unsigned>(frame)<<8);u->frameCopy=u->frame;FrameEvent event{u,id,mode,-1,true};Notify(Events()+0x288,reinterpret_cast<const bool*>(&event));}
__forceinline int X(Unit*u){switch(u->type){case 2:case 4:case 5:return u->path->staticX;default:if(u->path)return u->path->x;return 0;}}
__forceinline int Y(Unit*u){switch(u->type){case 2:case 4:case 5:return u->path->staticY;default:if(u->path)return u->path->y;return 0;}}
struct Tables{char gap[0x1160];int missiles;};struct Slot{Tables*t;void*other;};extern Slot g_aDataTables[4]; // 0x141D259C0
// iblis: differs actual16B slots/missileCount1160.
__forceinline int Count(unsigned char v){D2_ASSERT(v>=1&&v<=3);return g_aDataTables[v].t->missiles;}
void*sub_000000014023B720(void*); // 0x14023B720
unsigned short sub_000000014022D2B0(unsigned char,unsigned); // 0x14022D2B0
__forceinline int WeaponClass(Unit*u){auto w=static_cast<Unit*>(sub_000000014023B720(u));return w?sub_000000014022D2B0(w->version,static_cast<unsigned>(w->cls)):0;}
int sub_000000014023BB60(Unit*); // 0x14023BB60
int sub_000000014023C6E0(Unit*,Unit*,int,int); // 0x14023C6E0
int sub_000000014023CB60(Unit*); // 0x14023CB60
void sub_00000001400F0180(int,void*,void*,void*,bool); // 0x1400F0180
struct Sound{int id,other;};extern Sound g_hitSounds[14]; // 0x1418F8250
// iblis: differs actual14 two-DWORD sound entries, source direction-rate first member consumed.
// Full primary SkillsAma.cpp74. Actual local modern firstscan mask100003 retained; ordinary APIs opaque.
// 0x1401B7C90
int sub_00000001401B7C90(Unit*u,int id,int unusedLevel){auto v=Version(u);if(!sub_0000000140067390(v,id))return 0;auto skill=Used(u);if(!skill)return 0;int guid=skill->param4;auto target=sub_0000000140067470(guid,skill->param3);int range=sub_000000014023BB60(u);if(!target||!sub_000000014023C6E0(u,target,u->type==1?3:1,0)){target=Scan(u,0,0,range+4,0x100003,static_cast<unsigned>(guid),nullptr);if(!target)return 0;}--skill->param1;if(skill->param1>0){target=Scan(u,0,0,range+4,0x20003,static_cast<unsigned>(target->id),nullptr);if(!target)return 0;int y=Y(target),x=X(target);Direction(u,x,y);skill->param3=target->type;skill->param4=target->id;int skillId=skill->record->id;int percent=Param(v,skillId,1);int mode=1;if(id==248)mode=((skill->param2-skill->param1)&1)+1;Scale(u,percent,id,mode);unsigned hit=static_cast<unsigned>(sub_000000014023CB60(u))&15;D2_ASSERT(hit<14);sub_00000001400F0180(g_hitSounds[hit].id,u,nullptr,nullptr,false);}return 1;}
