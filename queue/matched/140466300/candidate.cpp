#include "D2Assert.h"
struct Game{char gap[0x106];unsigned char version;};
struct DynamicPath{unsigned short unused,x,unused4,y;};struct StaticPath{char gap[0x10];int x,y;};
struct Unit{int type;char gap[0x34];union{DynamicPath*path;StaticPath*fixed;};};
struct Skill{char gap[0x1C8];int min,scale;};
struct Effect{unsigned flags;Unit*unit;int skill,x,y,param,level,callbackParam,unknown28,unknown2C;int(*callback)(Game*,Unit*,Unit*,int,int);};
static_assert(sizeof(Effect)==0x38,"supported effect extent");
void* GetSkill(unsigned char,int); // 0x000000014006CD90
// iblis: differs legacy source spelling; ABI-identical to the verified prototype
int AreaCallback(Game*,Unit*,Unit*,int,int); // 0x0000000140466220
void ApplyArea(Game*,Effect*); // 0x00000001403B55B0
// Complete primary SkillAss1327 and supported585610 prove ordinary effect API and callback role. No callback implementation reconstruction.
inline int X(Unit*u){switch(u->type){case 2:case 4:case 5:return u->fixed->x;default:if(u->path){D2_ASSERT(u->path);return u->path->x;}return 0;}}
inline int Y(Unit*u){switch(u->type){case 2:case 4:case 5:return u->fixed->y;default:if(u->path){D2_ASSERT(u->path);return u->path->y;}return 0;}}
// Actual CLIENTS coordinate wrapper has no unit assert (Unknown_0045AE90.cpp83/103); path getter assertions retained.
inline int Linear(const Skill*s,int level){if(!s||level<=0)return 0;return s->min+(level-1)*s->scale;}
// 0x0000000140466300
int SKILLS_SrvDo141_BaalCorpseExplode(Game*g,Unit*u,int skill,int level){Effect effect={};effect.flags=0x3002;effect.x=X(u);effect.y=Y(u);effect.unit=u;effect.skill=285;effect.level=level;effect.callback=AreaCallback;effect.param=Linear((const Skill*)GetSkill(g->version,skill),level);ApplyArea(g,&effect);return 1;}
