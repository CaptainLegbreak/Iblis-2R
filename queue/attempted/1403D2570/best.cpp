#include "D2Assert.h"
// Complete AiThink4.cpp9181..9272 with modern local specialization: no classic quest/state precheck, first AI parameter column.
struct Unit;struct D2AiControlStrc;
struct Game{char p0[0x16c];unsigned context;int frame;};
struct Path{unsigned short f0,x,f4,y;char p8[8];int sx,sy;char p18[0xbf-0x18];unsigned char steps;};
struct SkillRow{short id;};
struct Skill{SkillRow*row;Skill*next;char p10[0x28];int level;char p3c[8];int owner;char p48[4];int excluded;};
struct SkillList{Skill*first;char p8[16];Skill*used;};
struct Event{unsigned char type;char p1[0x37];Event*next;};
struct Unit{int type,cls;char p8[0x20];unsigned low,high;char p30[8];Path*path;char p40[0xc0];SkillList*skills;char p108[0x24];unsigned context;char p130[0x18];Event*events;char p150[0x6d];unsigned char version;};
struct MonRow{char p0[0x94];short param[4][3];char pAC[0x1c4-0xac];short skills[8];signed char mode[8];};
struct Tick{char p0[0x10];Unit*target;char p18[0x10];MonRow*row;};
struct ModeChange{int mode;Unit*unit;Unit*target;int x,y;unsigned char direction,event;unsigned short u22;int velocity;unsigned char distance,done;unsigned short u2a;};
using Filter=int(*)(Unit*,Unit*);
Unit*Target(Game*,Unit*,D2AiControlStrc*,int*,int*,void*,Filter); // 0x0000000140485FC0
int SameLevel(Unit*,Unit*); // 0x00000001403CFB30
void Neutral(Game*,Unit*,int); // 0x000000014042C5B0
int Melee(Unit*,Unit*,int,int); // 0x0000000140283680
int Distance(Unit*,Unit*); // 0x00000001402CADB0
int DistanceXY(Unit*,int,int); // 0x00000001402CAF80
MonRow*MonRecord(unsigned char,int); // 0x000000014006CAE0
void ModeInfo(Unit*,int,ModeChange*); // 0x00000001403E5120
int ChangeMode(Game*,ModeChange*,int); // 0x00000001403E4A40
void Walk(Game*,Unit*,Unit*,int,int,int,unsigned char,unsigned short); // 0x000000014042C800
void RemoveEvent(Game*,Event*); // 0x0000000140335020
void SetEvent(Game*,Unit*,int,int,int,int,int); // 0x0000000140336780
__forceinline unsigned Roll(Unit*u){unsigned long long n=(unsigned long long)u->low*0x6ac690c5+u->high;u->low=(unsigned)n;u->high=(unsigned)(n>>32);return(unsigned)n;}
__forceinline int Uses(Unit*u,int id){MonRow*r=0;if(u->type==1)r=MonRecord(u->version,u->cls);if(!r)return 0;for(int i=0;i<8;++i)if(r->skills[i]==id)return 1;return 0;}
__forceinline int X(Unit*u){switch(u->type){case 2:case 4:case 5:return u->path->sx;default:return u->path?u->path->x:0;}}
__forceinline int Y(Unit*u){switch(u->type){case 2:case 4:case 5:return u->path->sy;default:return u->path?u->path->y:0;}}
__forceinline Skill*Highest(Unit*u,int id){if(!u->skills)return 0;Skill*best=0;for(auto s=u->skills->first;s;s=s->next)if(s->row->id==id&&!s->excluded&&(!best||s->owner==-1||(best->owner!=-1&&s->level>best->level)))best=s;return best;}
__forceinline unsigned NextContext(Game*g){if(!g)return~0u;unsigned n=g->context==0x7ffffffeu?1:g->context+1;g->context=n;return n;}
__forceinline void Used(Unit*u,Skill*s){if(u->skills)u->skills->used=s;}
__forceinline void Step(Unit*u){D2_ASSERT(u->type!=5);auto p=u->path;if(p)p->steps=0;}
__forceinline void Idle(Game*g,Unit*u,int n){for(auto e=u->events;e;){auto next=e->next;if(e->type==2)RemoveEvent(g,e);e=next;}SetEvent(g,u,2,g->frame+(n?n:1),0,0,0);}
__forceinline void Attack(Game*g,Unit*u,Unit*t,int mode){ModeChange change;ModeInfo(u,mode,&change);change.target=t;ChangeMode(g,&change,1);}
// 0x00000001403D2570
void AITHINK_AncientBarb1SkillHandler(Game*g,Unit*u,Tick*tick){auto row=tick->row;D2_ASSERT(u);auto target=tick->target;if(!target){int a,b;target=Target(g,u,reinterpret_cast<D2AiControlStrc*>(tick),&a,&b,0,SameLevel);if(!target){Neutral(g,u,25);return;}}int melee=Melee(u,target,0,0);int distance=Distance(u,target);int use=row->skills[0]>0&&Uses(u,row->skills[0])&&distance<row->param[0][0]&&row->param[1][0]>(int)(Roll(u)%100);if(!use){if(melee){if((int)(Roll(u)%100)<row->param[2][0]){if(Roll(u)&1)Attack(g,u,target,4);else Attack(g,u,target,5);}else Neutral(g,u,25);}else{Walk(g,u,target,2,0,0,1,0);Idle(g,u,10);}return;}int tx=X(target),ty=Y(target);int dx=tx-X(u),dy=ty-Y(u);int dist=DistanceXY(u,tx,ty);int scale=dist?dist:1;dx=dx*row->param[3][0]/scale;dy=dy*row->param[3][0]/scale;ModeChange change;ModeInfo(u,row->mode[0],&change);unsigned context=NextContext(g);Used(u,Highest(u,row->skills[0]));u->context=context;Step(u);change.x=dx+tx;change.y=dy+ty;change.event=100;ChangeMode(g,&change,0);}
