// Complete AiTatics384 UseSkill + CommonSkills632 GetSkillById + Units473 SetUsedSkill +Path1503.
// Modern context counter/source scope from independently exact Cold3C7300; eighth completion byte retained.
#include "D2Assert.h"
struct Game{char p0[0x16C];unsigned contextCounter;};
struct Row{short id;};
struct Skill{Row*row;Skill*next;char p10[0x34];int owner;};
struct SkillList{Skill*first;char p8[16];Skill*used;};
struct Path{char p0[0xBF];unsigned char steps;};
struct Unit{int type,classId,id,mode;char p10[0x28];Path*path;char p40[0xC0];SkillList*skills;char p108[0x1C];unsigned flags;char p128[4];unsigned context;};
struct ModeChange{int mode;Unit*unit;Unit*target;int x,y;unsigned char direction,event;unsigned short u22;int velocity;unsigned char distance,done;unsigned short u2A;};
void sub_00000001403E5120(Unit*,int,ModeChange*); // 0x1403E5120
// iblis: differs actual48B ModeChange prefix from fullprimary/submittedEndKnockback; allthree unchanged.
int sub_00000001403E4A40(Game*,ModeChange*,int); // 0x1403E4A40
void sub_000000014042C5B0(Game*,Unit*,int); // 0x14042C5B0
inline unsigned NextContext(Game*g){if(!g)return~0u;unsigned old=g->contextCounter;unsigned next=old==0x7ffffffeu?1:old+1;g->contextCounter=next;return next;}
// Complete D2MOO D2Skills2458 alternative original hierarchy, same source semantics.
inline Skill* GetSkill(Unit*u,int id,int owner){Skill*s=0;if(u->skills){s=u->skills->first;while(s&&(s->row->id!=id||s->owner!=owner))s=s->next;return s;}return 0;}
inline void SetUsed(Unit*u,Skill*s){D2_ASSERT(u);if(u->skills)u->skills->used=s;}
inline Path* DynamicPath(Unit*u){D2_ASSERT(u);D2_ASSERT(u->type!=5);return u->path;}
inline void SetStep(Path*p,unsigned char count){if(p){if(count>=1&&count<=19)p->steps=count-1;else p->steps=0;}}
// 0x14042C430
int sub_000000014042C430(Game*g,Unit*u,unsigned char mode,int id,Unit*target,int x,int y,unsigned char done){if(mode>=16)return 0;ModeChange change;sub_00000001403E5120(u,mode,&change);unsigned context=NextContext(g);D2_ASSERT(u);SetUsed(u,GetSkill(u,id,-1));u->flags|=0x40;u->context=context;SetStep(DynamicPath(u),1);change.target=target;change.x=x;change.y=y;change.done=done;if(sub_00000001403E4A40(g,&change,0))return 1;sub_000000014042C5B0(g,u,10);return 0;}

