#include "D2Assert.h"
struct Stats{char gap[0x1c];int flags;char tail[0xb10];unsigned state;};struct Unit{int type;char gap4[0x84];Stats*stats;char gap90[0x12d];unsigned char version;};struct Game{char gap[0x106];unsigned char version;};struct Skill{char gap[0x68];short missile;char gap6a[0x1ba];short startMana;};struct Tables{char gap[0x2d0];int states;char tail[0xe8c];int missiles;};struct Slot{Tables*t;void*unused;};
extern Slot data[4]; // 0x0000000141D259C0
// iblis: differs sixteen-byte dataset slots actual DWORDcounts2D0/1160.
void* GetSkill(unsigned char,int); // 0x0000000140067390
struct Record;struct StatRecord;
Record* Row(unsigned char,int); // 0x00000001400DD5D0
int Total(Stats*,int,StatRecord*); // 0x000000014020BB70
int Start(Game*,Unit*,int,int,int); // 0x00000001403F79D0
// Full primary SkillSor208 StartInferno uses allfive formals; fifth retained, no inferred deletion.
inline Tables* Table(unsigned char v){D2_ASSERT(v>=1&&v<=3);return data[v].t;}
inline bool State(Unit*u){if(!u)return false;switch(u->type){case 0:case 1:case 3:if(12<Table(u->version)->states){auto s=u->stats;return s&&s->flags<0&&(s->state&0x1000);}break;}return false;}
inline int Mana(Unit*u){if(!u||!u->stats)return 0;auto r=Row(u->version,8);if(!r)return 0;return Total(u->stats,0x80000,(StatRecord*)r);}
// Complete SkillSor267 plus current player-only mana gate (non-player units bypass resource test); ordinary StatsEx745 source boundary.
// 0x00000001403F7D10
int SKILLS_SrvSt11_Inferno_ArcticBlast(Game*g,Unit*u,int skill,int level){auto r=(const Skill*)GetSkill(g->version,skill);if(!r)return 0;if(!State(u)&&u&&u->type==0&&Mana(u)<(r->startMana<<8))return 0;const int missile=r->missile;if(missile<0||missile>=Table(g->version)->missiles)return 0;return Start(g,u,skill,level,missile);}
