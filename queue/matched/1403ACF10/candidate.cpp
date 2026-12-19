#include "D2Assert.h"
struct Game {char pad00[0x106];unsigned char version;char pad107[0x69];int frame;char pad174[0x18edc];int enabled;};
struct Object_1402019A0 {char pad00[0x188];int nextFrame;};
#pragma pack(push,1)
struct SkillFlagView {unsigned char low;unsigned short fromByte1;unsigned char high;};
#pragma pack(pop)
// non-original: independent byte/word flag views preserve the two retail tests; the selected bits equal flags&0x8000 and flags&0x20 for every 32-bit flag value.
struct Skill {char pad00[0x24];union {unsigned flags;SkillFlagView view;};char pad28[0x158];int calculation;};
int sub_00000001402C1610(unsigned char,Object_1402019A0*,int,int,int); // 0x00000001402C1610
inline bool SkillFlag(Skill* s,unsigned bit){return (s->flags>>bit)&1;}
inline int PeriodDelay(Game* g,Object_1402019A0* u,Skill* s,int id,int level){int value=sub_00000001402C1610(g->version,u,s->calculation,id,level);int delay=5;if(value>delay)delay=value;return delay;}
inline void SetPeriod(Game* g,Object_1402019A0* u,int delay){int frame=g->frame;int aligned=frame+delay-1;if(u->nextFrame<=frame)u->nextFrame=aligned-aligned%delay+1;}
// 0x00000001403ACF10
bool sub_00000001403ACF10(Game* game,Object_1402019A0* unit,Skill* skill,int id,int level){
 if(!game||!game->enabled||!(skill->view.fromByte1&0x80)||!(skill->view.low&0x20))return false;
 int frame=game->frame;D2_ASSERT(unit);
 if(unit->nextFrame<=frame){int delay=PeriodDelay(game,unit,skill,id,level);SetPeriod(game,unit,delay);return false;}return true;
}
