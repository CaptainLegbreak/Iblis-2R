#include "D2Assert.h"
// Full primary Client GfxUtil/Missile callbacks, validated ClientDo source prefix.
struct Skill {char a[0x14];unsigned flags;char b[0xC];int p1,p2,p3,p4;};
struct Skills {void* first;void* left;void* right;Skill* used;};
struct Object_1401B5340 {unsigned type;int cls,id,mode;void* data;char a18[0x20];void* path;char a40[0xC];unsigned frame,frameCopy,seqSpeed;int animationCounter;int currentFrame,frameCount;char a64[0x9C];Skills* skills;char a108[0x24];int owner;char a130[0x8D];unsigned char version;};
using Unit=Object_1401B5340;
inline unsigned char Version(Unit*u){if(!u)return 0;return u->version;}
inline Skill* Used(Unit*u){D2_ASSERT(u);auto s=u->skills;return s?s->used:nullptr;}
struct Record_1401B7560 {char a[0x140];short missile;char b[0x4E];int calc[2];};
Record_1401B7560* sub_0000000140067390(unsigned char,int); // 0x0000000140067390
int sub_000000014028D240(unsigned char,Object_1401B5340*,int,int,int); // 0x000000014028D240
struct Tables{char a[0x1160];int missiles;};struct Slot{Tables* tables;void* unused;};
extern Slot g_aDataTables[]; // 0x0000000141D259C0
inline Tables* GetTables(unsigned char v){D2_ASSERT(v>=1&&v<=3);return g_aDataTables[v].tables;}
struct D2UnitStrc;
int sub_0000000140180A70(Unit*,int*,int*); // 0x0000000140180A70
// iblis: differs same actual Unit prefix as canonical opaque target-coordinate helper.
unsigned char sub_000000014023A290(D2UnitStrc*,int,int); // 0x000000014023A290
void Submit(Unit*,int,int,int,int,int,int,int,int); // 0x0000000140111270
// iblis: differs same actual Unit prefix/complete nine-input owner-request ABI established by Start32.
extern const unsigned char eightWay[]; // 0x000000014163C870
extern const signed char deltaX[]; // 0x000000014163C850
extern const signed char deltaY[]; // 0x000000014163C8F0
extern const unsigned char baseDirections[8]; // 0x00000001416335E8
extern const unsigned char frameDirections[8][9]; // 0x000000014171F890
struct Path{unsigned short fracX,x,fracY,y;char a[8];int sx,sy;};
inline int PathX(Path*p){D2_ASSERT(p);return p->x;} inline int PathY(Path*p){D2_ASSERT(p);return p->y;} inline int X(Unit*u){switch(u->type){case 2:case 4:case 5:return static_cast<Path*>(u->path)->sx;default:if(u->path)return PathX(static_cast<Path*>(u->path));return 0;}}
inline int Y(Unit*u){switch(u->type){case 2:case 4:case 5:return static_cast<Path*>(u->path)->sy;default:if(u->path)return PathY(static_cast<Path*>(u->path));return 0;}}
// Modern callback catches up all elapsed frame steps (previous frame60/current5C),
// rather than the primary classic single-frame clamping. Fixed eight-by-nine source direction table unchanged.
// 0x000000014017C410
int GFXUTIL_SkillDoFrameOffset(Unit*u,int id,int level){auto version=Version(u);auto r=sub_0000000140067390(version,id);if(!r)return 0;int missile=r->missile;if(missile<0||missile>=GetTables(version)->missiles)return 0;auto skill=Used(u);if(!skill)return 0;int x=skill->p1,y=skill->p2;if((!x||!y)&&!sub_0000000140180A70(u,&x,&y))return 0;auto direction=sub_000000014023A290(reinterpret_cast<D2UnitStrc*>(u),x,y);unsigned char index=eightWay[direction]&7;int originX=X(u),originY=Y(u);int d=baseDirections[index];int px=originX+deltaX[d],py=originY+deltaY[d];long long current=u->currentFrame>>8;long long previous=(u->frameCount>>8)+1;for(long long frame=previous;frame<=current;++frame){if(frame>=4&&frame<=12){unsigned char dir=frameDirections[index][frame-4];if(dir!=99){px+=deltaX[dir];py+=deltaY[dir];}Submit(u,missile,px,py,id,level,u->owner,0,0);}}return 1;}



