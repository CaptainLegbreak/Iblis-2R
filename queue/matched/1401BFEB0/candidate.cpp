#include "D2Assert.h"
extern "C" void* memset(void*,int,unsigned long long);
#pragma intrinsic(memset)
struct D2UnitStrc;struct Object_1402019A0;
struct StatList{char padding[0x1C];int flags;char gap20[0xB30-0x20];unsigned int StatFlags[2];};
struct Unit{int type,cls;char gap8[0x20];unsigned int lowSeed,highSeed;char gap30[0x10];void*animSeq;char gap48[4];int frame,frame2;char gap54[8];int seqFrame,seqFrame2,frameCount;short missileFrames;char gap6A[0x1E];StatList*stats;char gap90[0x1BD-0x90];unsigned char version;};
struct Record_1401B7560{char prefix[0x84];int rangeCalc;char gap88[0xB8];short missileA,missileB;char gap144[0x4C];int calc0,calc1;char gap198[0x20];int params[8];};
Record_1401B7560*sub_000000014006CD90(unsigned char,int); // 0x14006CD90
// iblis: differs same actual Skills record fields range84/missile140/142/calc190/194.
int sub_00000001401B7730(Unit*,int*,int*); // 0x1401B7730
// iblis: differs actual Unit prefix identity, complete source-known target position API opaque.
int sub_00000001402C1610(unsigned char,Object_1402019A0*,int,int,int); // 0x1402C1610
struct D2MissileStrc{unsigned flags;D2UnitStrc*owner,*origin,*target;int missile,x,y,targetX,targetY,gfx,velocity,skill,level,loops;unsigned unused48,unused4C;int frame,activate,attack,range,light;char gap64[4];int castId;char gap6C[4];int initializer,initArg;char payload78[0x20];};
static_assert(sizeof(D2MissileStrc)==0x98,"actual standard spawn descriptor");
void*sub_00000001401316E0(D2MissileStrc*,int); // 0x1401316E0
struct Record_1400DD730{char gap[0x1A0];unsigned char frames;};
Record_1400DD730*sub_00000001400DD730(unsigned char,int); // 0x1400DD730
// iblis: differs only the Missiles record frame count at 0x1A0 is read here
struct Registry_14028B4C0;
Registry_14028B4C0*sub_000000014028B4C0(); // 0x14028B4C0
void sub_00000001400780C0(char*,const void*); // 0x1400780C0
Unit*sub_0000000140073B10(int); // 0x140073B10
extern int g_PlayerIndex; // 0x141EBE5EC
struct Tables{char gap[0x2D0];int states;char gap2D4[0x1160-0x2D4];int missiles;};struct Slot{Tables*t;void*other;};extern Slot g_aDataTables[4]; // 0x141E14C40
// iblis: differs actual16B slots/missileCount1160/stateCount2D0.
__forceinline Tables*DataTables(unsigned char v){D2_ASSERT(v>=1&&v<=3);return g_aDataTables[v].t;}
inline unsigned char Version(Unit*u){if(!u)return 0;return u->version;}
inline int Evaluate(unsigned char v,Unit*u,int calc,int id,int level){return sub_00000001402C1610(v,reinterpret_cast<Object_1402019A0*>(u),calc,id,level);}
inline unsigned int Roll(Unit*u,int max){D2_ASSERT(u);unsigned long long s=u->highSeed+0x6AC690C5ull*u->lowSeed;u->lowSeed=(unsigned)s;u->highSeed=(unsigned)(s>>32);return (unsigned)s&(max-1);}
inline int Max(int a,int b){return a>b?a:b;}
inline int Min(int a,int b){return a<b?a:b;}
inline int Clamp(int n){return Min(Max(n,0),0x7FFF);}
struct UnitEvent{Unit*u;};
inline void Announce(Unit*m){char*t=reinterpret_cast<char*>(sub_000000014028B4C0())+0x168;const UnitEvent e={m};sub_00000001400780C0(t,&e);}
#define MAXV(a,b) ((a)>(b)?(a):(b))
#define MINV(a,b) ((a)<(b)?(a):(b))
inline void SetMissileFrames(Unit*m,int range){if(m->type==3&&range){Record_1400DD730*r=sub_00000001400DD730(m->version,m->cls);if(r){int n=(r->frames*256)/range;m->missileFrames=MINV(MAXV(n,0),0x7FFF);Announce(m);}}}
inline int CheckState12(Unit*u){switch(u->type){case 0:case 1:case 3:break;default:return 0;}if(DataTables(u->version)->states<=12)return 0;StatList*s=u->stats;return s&&s->flags<0&&(s->StatFlags[0]&0x1000);}
// Complete SkillDesc CltDoRandomMissile, D2R announces the new missile and checks the local player.
// 0x1401BFEB0
Unit*sub_00000001401BFEB0(Unit*u,int id,int level){
 unsigned char v=Version(u);
 Record_1401B7560*row=sub_000000014006CD90(v,id);
 if(!row)return 0;
 int missile=row->missileA;
 if(missile<0)return 0;
 int count=DataTables(v)->missiles;
 if(missile>=count)return 0;
 int missileB=row->missileB;
 if(missileB<0||missileB>=count)missileB=-1;
 int range;
 D2MissileStrc p;
 {
 int x;
 int y;
 if(!sub_00000001401B7730(u,&x,&y))return 0;
 if(missileB>=0&&Roll(u,2))missile=missileB;
 range=Evaluate(v,u,row->calc0,id,level);
 range=range<1?1:range;
 memset(&p,0,sizeof(p));
 p.missile=missile;p.flags=0x8020;p.owner=reinterpret_cast<D2UnitStrc*>(u);p.origin=reinterpret_cast<D2UnitStrc*>(u);
 p.skill=id;p.level=level;p.targetX=x;p.targetY=y;p.range=range;
 }
 Unit*m=static_cast<Unit*>(sub_00000001401316E0(&p,0));
 if(m)SetMissileFrames(m,range);

 if(sub_0000000140073B10(g_PlayerIndex)!=u&&u&&CheckState12(u)){
  if(u->animSeq){int f=(u->frame&0xFF)+0x800;u->frameCount=0x500;u->frame=f;u->frame2=f;}
  else{int f=((u->seqFrame>>8)-2)*256;u->seqFrame=f;u->seqFrame2=f;}
 }
 return m;
}
