#include "D2Assert.h"
struct Game{char p[0x106];unsigned char version;};struct StatList;struct StatRecord;struct Record_1400F94C0;struct Object_1402019A0;
struct Unit{char p[0x54];int sequenceSpeed;char p58[4];int frame;char p60[0x88-0x60];StatList*stats;char p90[0x124-0x90];unsigned flags;char p128[0x1BD-0x128];unsigned char version;};
struct SkillRecord{char p[0x190];int formula;};
void* sub_000000014006CD90(unsigned char,int); // 0x14006CD90
int sub_00000001402C1610(unsigned char,Object_1402019A0*,int,int,int); // 0x1402C1610
Record_1400F94C0* sub_00000001400F94C0(unsigned char,int); // 0x1400F94C0
int sub_0000000140250F10(StatList*,int,StatRecord*); // 0x140250F10
int MaxLife(Unit*); // 0x140256210
void SetStat(Unit*,int,int,unsigned short); // 0x140254410
inline int Total(Unit*u,int stat){auto s=u->stats;if(!s)return 0;auto r=sub_00000001400F94C0(u->version,stat);if(!r)return 0;return sub_0000000140250F10(s,stat<<16,reinterpret_cast<StatRecord*>(r));}
inline int Ratio(int value,int multiplier,int divisor){if(!divisor)return 0;if(value>0x100000){if(divisor*16>(value&~15))return(int)(value*(long long)multiplier/divisor);return multiplier*(value/divisor);}if(multiplier>0x10000){if(divisor*16>(multiplier&~15))return(int)(value*(long long)multiplier/divisor);return value*(multiplier/divisor);}return multiplier*value/divisor;}
// Full ordinary SkillMonst.cpp494, table14164C9F0 slot86. Retail one-assert frame accessor inlined, actual low shifted-frame check retained.
// 0x140475D60
int MaggotDown(Game*g,Unit*u,int skill,int level){auto r=reinterpret_cast<SkillRecord*>(sub_000000014006CD90(g->version,skill));if(r){if(u)u->flags|=0x40;D2_ASSERT(u);if((u->frame>>8)<=0)u->sequenceSpeed=0;int percent=sub_00000001402C1610(g->version,reinterpret_cast<Object_1402019A0*>(u),r->formula,skill,level);if(percent>0){int hp=Total(u,6);int max=MaxLife(u);hp+=Ratio(hp,percent,100);if(hp>=max)hp=max;SetStat(u,6,hp,0);}return 1;}return 0;}
