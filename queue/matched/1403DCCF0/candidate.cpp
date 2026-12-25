#include "D2Assert.h"
struct StatList;struct StatRecord;struct Record_1400DD5D0;
struct Path{unsigned short unused,x,unused4,y;};struct StaticPath{char before[0x10];int x,y;};
struct D2UnitStrc{int type;char gap04[0x38-4];union{Path*path;StaticPath*staticPath;};char gap40[0x88-0x40];StatList*stats;char gap90[0x1BD-0x90];unsigned char version;};
struct D2GameStrc{char before[0x16C];unsigned contextCounter;};
Record_1400DD5D0*sub_00000001400DD5D0(unsigned char,int); // 0x00000001400DD5D0
int GetTotal(StatList*,int,StatRecord*); // 0x000000014020BB70
inline int Level(D2UnitStrc*u){if(!u)return 0;auto s=u->stats;if(!s)return 0;auto r=sub_00000001400DD5D0(u->version,12);if(!r)return 0;return GetTotal(s,12<<16,reinterpret_cast<StatRecord*>(r));}
inline unsigned NextContext(D2GameStrc*g){if(!g)return~0u;unsigned old=g->contextCounter;unsigned next=old==0x7ffffffeu?1:old+1;g->contextCounter=next;return next;}
__forceinline int GetX(D2UnitStrc*u){switch(u->type){case 2:case 4:case 5:return u->staticPath->x;default:if(u->path)return u->path->x;return 0;}}
__forceinline int GetY(D2UnitStrc*u){switch(u->type){case 2:case 4:case 5:return u->staticPath->y;default:if(u->path)return u->path->y;return 0;}}
struct D2MissileStrc{unsigned flags;D2UnitStrc*owner;D2UnitStrc*origin;D2UnitStrc*target;int missileId,x,y,targetX,targetY,gfx,velocity,skillId,skillLevel,loops;char gap48[0x20];int castId;char gap6c[4];unsigned initMode,initArg;char gap78[0x20];};
static_assert(sizeof(D2MissileStrc)==0x98,"actualparameters");
D2UnitStrc*Create(D2GameStrc*,D2MissileStrc*); // 0x00000001403AEEA0

const int XOffsets[4]={0,1,0,-1}; // 0x0000000141646A00
const int YOffsets[4]={-1,0,1,0}; // 0x00000001416303A0

// Sends two missiles of kind 225 to each of the four sides of the unit.
// 0x00000001403DCCF0
void sub_00000001403DCCF0(D2GameStrc*g,D2UnitStrc*u,int mod,int unique){
 D2MissileStrc p={};p.flags=0x21;p.owner=u;p.x=GetX(u);p.y=GetY(u);p.skillLevel=Level(u);p.castId=NextContext(g);
 p.missileId=225;p.initMode=1;
 for(int j=0;j<4;++j){int x=GetX(u);int y=GetY(u);int targetX=XOffsets[j]+x;int targetY=YOffsets[j]+y;for(int i=0;i<2;++i){p.initArg=i;p.targetX=targetX;p.targetY=targetY;Create(g,&p);}}
}



