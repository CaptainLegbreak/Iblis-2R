#include "D2Assert.h"
struct Seed{unsigned low,high;};
struct Data{char gapC[12];short skill,level,total;char gap12[2];float current;char gap18[0x28];int input9;};
struct Stat{char gap[0x14];unsigned flags;};struct StatLink{char gap[0x18];Stat*stat;};
struct D2UnitStrc;struct Path;struct Motion{unsigned flags;int x,y,z,vx,vy,start;char gap1C[8];int acceleration;char gap28[0x20];float duration;};struct Gfx{char gap[0x448];Motion*motion;};
struct D2UnitStrc{int type,classId,id,mode;Data*data;char gap18[0x10];Seed seed;char gap30[8];Path*path;char gap40[0x38];Gfx*gfx;char gap80[0x80];StatLink*statlink;char gap108[0x24];int castId;};
struct Path{unsigned precisionX,precisionY;char gap8[8];int staticX,staticY;char gap18[0x28];D2UnitStrc*unit;int flags,steps;char gap50[0x50];int velocity;char gapA4[4];int maxvelocity;};
struct Unit;int sub_00000001402D7680(Unit*); // 0x1402D7680
int sub_00000001402D76A0(Unit*); // 0x1402D76A0
D2UnitStrc*sub_0000000140132810(D2UnitStrc*,int,int,int,int,int,int,int,int); // 0x140132810
struct PointU_14028BD30{unsigned x,y;};struct PointI_14028BD30{int x,y;};
void sub_000000014028BD30(PointU_14028BD30,PointU_14028BD30,PointI_14028BD30*,unsigned*); // 0x14028BD30
struct Mover_14026C0B0;void sub_000000014026C0B0(Mover_14026C0B0*,float); // 0x14026C0B0
inline int X(D2UnitStrc*u){switch(u->type){case 2:case 4:case 5:return u->path->staticX;default:if(u->path)return (unsigned short)(u->path->precisionX>>16);return 0;}}
inline int Y(D2UnitStrc*u){switch(u->type){case 2:case 4:case 5:return u->path->staticY;default:if(u->path)return (unsigned short)(u->path->precisionY>>16);return 0;}}
inline int Skill(D2UnitStrc*u){if(u&&u->type==3&&u->data)return u->data->skill;return 0;}
inline int Level(D2UnitStrc*u){if(u&&u->type==3&&u->data)return u->data->level;return 0;}
inline int Input9(D2UnitStrc*u){if(u&&u->type==3&&u->data)return u->data->input9;return 0;}
inline unsigned long long Roll(Seed*s){unsigned long long n=s->high+0x6AC690C5ull*s->low;s->low=(unsigned)n;s->high=(unsigned)(n>>32);return n;}
__forceinline unsigned Limited(Seed*s,int max){if(max<=0)return 0;if((max-1)&max)return (unsigned)Roll(s)%max;return(unsigned)(Roll(s)&(max-1));}
inline Path*GetPath(D2UnitStrc*u){D2_ASSERT(u);D2_ASSERT(u->type!=5);return u->path;}
inline void SetToPoint(Path*p,int x,int y){if(p){PointU_14028BD30 to{((unsigned)x<<16)+0x8000u,((unsigned)y<<16)+0x8000u};PointU_14028BD30 from{p->precisionX,p->precisionY};PointI_14028BD30 step;unsigned direction;sub_000000014028BD30(from,to,&step,&direction);sub_000000014026C0B0(reinterpret_cast<Mover_14026C0B0*>(p),(float)(unsigned char)direction);}}
inline int Total(D2UnitStrc*u){if(u&&u->type==3&&u->data)return u->data->total;return 0;}
inline void SetTotal(D2UnitStrc*u,int n){if(u&&u->type==3&&u->data){int clipped=n>-32768?n:-32768;clipped=clipped<32767?clipped:32767;u->data->total=(short)clipped;}}
// Complete ordinary Path724 setter, modern local frozen-state guard from this positively identified caller; no opaque/helper reconstruction.
inline void SetVelocity(Path*p,int value){if(p){auto unit=p->unit;if(unit&&unit->statlink&&unit->statlink->stat&&(unit->statlink->stat->flags&0x1000))return;if(value!=p->velocity)p->steps=15;p->velocity=value;p->maxvelocity=value;}}
// Complete GfxUtil494 ballistic body; modern duration float48 retains40Hz encoding. Native32 wrap arithmetic explicit.
inline void Ballistic(D2UnitStrc*u,int speed,int frames){auto g=u->gfx;if(!g)return;auto m=g->motion;if(!m)return;m->flags|=2;int f=1;if(frames>1)f=frames;m->duration=(float)(int)(40u*(unsigned)f);speed=(int)((unsigned)speed<<11);m->x=0;m->y=0;m->z=speed;if(!m->acceleration)m->acceleration=-4096;m->vx=0;m->vy=0;int term=(int)((unsigned)m->acceleration*(unsigned)f*(unsigned)f);int numerator=(int)(0u-(unsigned)speed-(unsigned)(term/2));m->start=numerator/f;}
// Full primaryMissile1822 and validated Hit48; actual modern9input OwnerRequest, input9 Data40 and floatdirection/velocity-local fields labelled above. Bothcallback inputs retained (second unused in fullbody).
// 0x14012D880
int sub_000000014012D880(D2UnitStrc*u,D2UnitStrc*unused){const int xs[]={0,1,1,1,0,-1,-1,-1};const int ys[]={1,1,0,-1,-1,-1,0,1};int x=X(u),y=Y(u);int input=Input9(u);sub_0000000140132810(u,0x58,0,0,Skill(u),Level(u),u->castId,0,input);for(int i=0;i<8;++i){int px=(int)((unsigned)x+(unsigned)xs[i]),py=(int)((unsigned)y+(unsigned)ys[i]);auto child=sub_0000000140132810(u,0x59,0,0,sub_00000001402D76A0(reinterpret_cast<Unit*>(u)),sub_00000001402D7680(reinterpret_cast<Unit*>(u)),u->castId,0,input);if(child)SetToPoint(GetPath(child),px,py);auto newer=sub_0000000140132810(u,0x1A1,px,py,sub_00000001402D76A0(reinterpret_cast<Unit*>(u)),sub_00000001402D7680(reinterpret_cast<Unit*>(u)),u->castId,0,input);if(newer){int frames=Total(newer);frames=(int)((unsigned)frames-Limited(&u->seed,frames/2));SetTotal(newer,frames);auto path=GetPath(newer);SetVelocity(path,(int)Limited(&u->seed,path->velocity));Ballistic(newer,30,frames);}}return 1;}
