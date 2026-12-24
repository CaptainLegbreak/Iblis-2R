#include "D2Assert.h"
extern "C" void*__cdecl memset(void*,int,unsigned long long);
#pragma intrinsic(memset)
struct Point{int x,y;};struct Path{unsigned short fx,x,fy,y;char a8[8];int sx,sy;};
struct MissileData{char a[8];short activate;char aA[6];short totalFrames;char a12[0x1E];Point target;};
// Partial actual current missile-data prefix only, activate8/total10/target30 independently consumed; not a full extent claim.
struct Motion{unsigned flags;int x,y,z;};struct Gfx{char a[0x448];Motion*motion;};
struct Stats{char a[0x1C];int flags;};struct Skill{char a[0x24];int p1;};struct SkillList{char a[0x18];Skill*used;};
struct D2UnitStrc{int type,cls,id,mode;MissileData*data;char a18[0x20];Path*path;char a40[0xC];unsigned frame,frameCopy,seqSpeed;int counter,current,previous,frameCount;unsigned short speed;char a6A[0xE];Gfx*gfx;void*a80;Stats*stats;char a90[0x70];SkillList*skills;char a108[0x1C];unsigned flags;int a128,owner;char a130[0x8D];unsigned char version;};
struct Record_1401B7560{char a[0x16C];int clientCalc;char a170[0x20];int calc[2];};
Record_1401B7560*sub_0000000140067390(unsigned char,int); // 0x0000000140067390
struct Object_1401B5340;
int sub_000000014028D240(unsigned char,Object_1401B5340*,int,int,int); // 0x000000014028D240
inline unsigned char Version(D2UnitStrc*u){if(!u)return 0;return u->version;}
inline int Type(D2UnitStrc*u){if(!u)return 6;return u->type;}
inline int Owner(D2UnitStrc*u){if(!u)return -1;return u->owner;}
inline Skill*Used(D2UnitStrc*u){D2_ASSERT(u);auto s=u->skills;if(!s)return nullptr;return s->used;}
inline int PathX(Path*p){D2_ASSERT(p);return p->x;}inline int PathY(Path*p){D2_ASSERT(p);return p->y;}
inline int X(D2UnitStrc*u){switch(u->type){case 2:case 4:case 5:return u->path->sx;default:if(u->path)return PathX(u->path);return 0;}}
inline int Y(D2UnitStrc*u){switch(u->type){case 2:case 4:case 5:return u->path->sy;default:if(u->path)return PathY(u->path);return 0;}}
struct Tables{char a[0x2D0];int stateCount;char a2D4[0xE8C];int missileCount;};struct D2DataTablesSlotStrc{Tables*tables;void*unused;};
extern D2DataTablesSlotStrc g_aDataTables[]; // 0x0000000141D259C0
__forceinline Tables*GetTables(unsigned char v){D2_ASSERT(v>=1&&v<=3);return g_aDataTables[v].tables;}
int sub_00000001401B4790(D2UnitStrc*,int); // 0x00000001401B4790
// iblis: differs same actual Unit prefix projection as canonical Unit.
int sub_0000000140180A70(D2UnitStrc*,int*,int*); // 0x0000000140180A70
// iblis: differs same actual Unit prefix projection as canonical helper.
struct D2MissileStrc{unsigned flags;D2UnitStrc*owner;D2UnitStrc*origin;D2UnitStrc*target;int missile,x,y,targetX,targetY,gfx,velocity,skill,level,loops;char payload48[0x14];int range;char payload60[8];int castId;char payload6C[4];int initializer,initArg;int input9;char payload7C[0x1C];};
void*sub_0000000140110210(D2MissileStrc*,int); // 0x0000000140110210
struct Record_1400C5F30{char a[0x1A0];unsigned char animLen;};
Record_1400C5F30*sub_00000001400C5F30(unsigned char,int); // 0x00000001400C5F30
char*Events(); // 0x0000000140244490
void Notify(char*,const bool*); // 0x000000014006E4A0
// Canonical legacy bool* view retained. Actual independently proven8B Unit* internal engine event payload, no network packet/API implementation.
inline void Signal(D2UnitStrc*unit){auto manager=Events();Notify(manager+0x168,reinterpret_cast<const bool*>(&unit));}
// Same real8B Unit event payload through by-value pointer parameter object, no extra signal or uses.
inline void SetAnimationSpeed(D2UnitStrc*u,int speed){D2_ASSERT(u);int bounded=speed>0?speed:0;bounded=bounded<32767?bounded:32767;u->speed=static_cast<unsigned short>(bounded);Signal(u);}
inline void SetFrames(D2UnitStrc*u,int divisor){if(u&&u->type==3&&divisor){auto rec=sub_00000001400C5F30(Version(u),u->cls);if(rec)SetAnimationSpeed(u,(rec->animLen<<8)/divisor);}}
inline int TotalFrames(D2UnitStrc*u){if(u&&u->type==3&&u->data)return u->data->totalFrames;return 0;}
inline void ScaleUp(int*x,int*y){int d=*x**x+*y**y;if(d<4){*x<<=2;*y<<=2;d=*x**x+*y**y;}if(d<16){*x<<=1;*y<<=1;}}
inline void ScaleDown(int*x,int*y){int yy=*y,xx=-*x;while(xx*xx+yy*yy>3){yy/=2;xx/=2;}*x=yy;*y=xx;}
__forceinline bool StateCheck(D2UnitStrc*u,int state){switch(Type(u)){case 0:case 1:case 3:if(state>=0&&state<GetTables(Version(u))->stateCount){auto s=u->stats;return s&&s->flags<0&&(reinterpret_cast<unsigned*>(reinterpret_cast<unsigned char*>(s)+0xB30)[state>>5]&(1u<<(state&31)))!=0;}}return false;}
// Full primary SkillDesc1406; actual Skills347/374 direction routines, UnknownDF4B0377 animation-rate helper and source-known internal notify; current 152B descriptor range5C.
// 0x00000001401BAF10
int SKILLDESC_CltDoMissileLine(D2UnitStrc*u,int id,int level){auto v=Version(u);auto row=sub_0000000140067390(v,id);if(!row)return 0;const int missile=sub_00000001401B4790(u,id);if(missile<0||missile>=GetTables(v)->missileCount)return 0;int x,y;if(!sub_0000000140180A70(u,&x,&y))return 0;const int count=sub_000000014028D240(v,reinterpret_cast<Object_1401B5340*>(u),row->calc[0],id,level);int sx=x-X(u),sy=y-Y(u);ScaleUp(&sx,&sy);ScaleDown(&sx,&sy);x+=-(sx*count/2);y+=-(sy*count/2);const int range=sub_000000014028D240(v,reinterpret_cast<Object_1401B5340*>(u),row->calc[1],id,level);D2MissileStrc p;memset(&p,0,sizeof(p));p.flags=0x20;p.owner=u;p.origin=u;p.skill=id;p.level=level;p.missile=missile;p.range=range;for(int i=0;i<count;++i){p.targetY=y;p.targetX=x;auto created=static_cast<D2UnitStrc*>(sub_0000000140110210(&p,0));if(created)SetFrames(created,TotalFrames(created));x+=sx;y+=sy;}if(StateCheck(u,12)){u->frame=(8<<8)+(u->frame&255);u->frameCopy=u->frame;u->frameCount=0x600;}return 1;}

