#include "D2Assert.h"
extern "C" float atan2f(float,float);
struct PointU{unsigned x,y;};struct PointI{int x,y;};struct Point16{unsigned short x,y;};
#pragma pack(push,1)
struct Path{PointU position;char gap8[0x28];int current,count;char gap38[0x10];unsigned flags;char gap4C[4];int type;char gap54[0x3A];PointI direction,step;char gap9E[2];int velocity;char gapA4[0x24];Point16 points[78];char gap200[0x2C];float axisX,axisY,activity;long long timestamp;};
#pragma pack(pop)
// Source-defined78 pathpoints, actual unaligned vector offsets8E/96 require packed field view. Modern local interpolation fields22C..238 labelled inferred, no original identity claim.
void sub_000000014028BD30(PointU,PointU,PointI*,unsigned*); // 0x14028BD30
// iblis: differs equivalent actual packed8B coordinate value types and output pointers.
float PATH_WrapDirectionValue(float,float,float); // 0x14026A2F0
void sub_000000014026C0B0(Path*,float); // 0x14026C0B0
// iblis: differs same actual dynamic path/mover identity, consumed prefixes.
extern const unsigned long long g_000000014163B310;   // 0x000000014163B310
// iblis: differs same actual read-only eight-byte zero value viewed as two signed components; canonical unsignedlonglong storage identical, typed snapshot enables actual two vector assignments.
extern unsigned long long g_0000000141EFA878; // 0x141EFA878
inline const float&Clamp(const float&value,const float&low,const float&high){return value<low?low:(value>high?high:value);}
inline unsigned Center(unsigned short value){return((unsigned)value<<16)+0x8000u;}
// Complete primary D2MOO PathMisc1049. Current95032 pathType17 local timestamp/axis-angle interpolation ported from this already identified target; all external dependencies matched ordinary math/path APIs, no unknown routine/protection work.
// Actual packed coordinate field and non-original returned-heading snapshot preserve the proved GetDirection no-escape output contract.
// Actual current int result is same-tile prediction, or1 on exhausted points, unlike classic void caller projection.
// 0x14028BE90
int sub_000000014028BE90(Path*p,int normalize,int force){PointU target{Center(p->points[p->current].x),Center(p->points[p->current].y)};while(target.x==p->position.x&&target.y==p->position.y){if(p->current<p->count-1){++p->current;target.x=Center(p->points[p->current].x);target.y=Center(p->points[p->current].y);}else{const PointI zero=(*(const PointI*)&g_000000014163B310);p->direction=zero;p->step=zero;p->velocity=0;p->current=p->count;return 1;}}PointI direction;unsigned heading;{unsigned rawHeading;sub_000000014028BD30(p->position,target,&direction,&rawHeading);heading=rawHeading;}p->direction=direction;if(p->flags&0x200)heading=(heading-32)&63;PointI step{(int)((unsigned)direction.x*(unsigned)p->velocity)>>8,(int)((unsigned)direction.y*(unsigned)p->velocity)>>8};p->step=step;int same=(unsigned short)(target.x>>16)==(unsigned short)((p->position.x+step.x)>>16)&&(unsigned short)(target.y>>16)==(unsigned short)((p->position.y+step.y)>>16);if(force||(same&&normalize)){float value;if(p->type==17){long long elapsed=(long long)((unsigned long long)g_0000000141EFA878-(unsigned long long)p->timestamp);float seconds=(float)elapsed/1000000000.0f;if(!(seconds>0.033f||p->activity>=0.7f))return same;float axisY=p->axisY;float axisX=p->axisX;float squared=axisX*axisX;squared+=axisY*axisY;if(!(squared>1.1754943508222875e-35f))return same;const float upper=64.0f;float angle=-atan2f(axisX,axisY)-2.356194496154785f;angle=PATH_WrapDirectionValue(angle,-3.1415927410125732f,3.1415927410125732f);float scaled=(angle-(-3.1415927410125732f))*10.18591594696045f+0.0f;value=Clamp(scaled,0.0f,upper);}else value=(float)(unsigned char)heading;sub_000000014026C0B0(p,value);}return same;}




