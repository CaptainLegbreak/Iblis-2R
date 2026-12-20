#include "D2Assert.h"
struct StatList{char a[0x1C];int flags;char b[0xB18];unsigned deathDelay;};struct StatRecord;struct Record_1400F94C0;
struct Unit{int type,cls,id,mode;char a10[0x78];StatList*stats;char a90[0x94];unsigned flags,flagsEx;char a12C[0x91];unsigned char version;};
Record_1400F94C0*StatCost(unsigned char,int); // 0x00000001400F94C0
int GetTotal(StatList*,int,StatRecord*); // 0x0000000140250F10
void SetStat(Unit*,int,int,unsigned short); // 0x0000000140254410
// iblis: differs actual submitted254410 definition establishes fourth ushort layer, independently exact3C84D0/3C83D0 preserve this canonical view; older int declarations are weak.
int MaxLife(Unit*); // 0x0000000140256210
struct Tables{char a[0x2D0];int states;};struct D2DataTablesSlotStrc{Tables*tables;void*unused;};
extern D2DataTablesSlotStrc g_aDataTables[]; // 0x0000000141E14C40
__forceinline Tables*GetTables(unsigned char v){D2_ASSERT(v>=1&&v<=3);return g_aDataTables[v].tables;}
inline int Dead(Unit*u){if(!u)return true;if(u->flags&0x10000)return true;switch(u->type){case 0:return u->mode==0||u->mode==17;case 1:return u->mode==0||u->mode==12;default:return (u->flagsEx&0x4000000)!=0;}}
// Actual current default-unit death flag replaces classic unconditional default true; preserves both actual flag words.
inline bool Delayed(Unit*u){switch(u->type){case 0:case 1:case 3:if(GetTables(u->version)->states>92){auto s=u->stats;return s&&s->flags<0&&(s->deathDelay&0x10000000)!=0;}default:return false;}return false;}
inline int Life(Unit*u){if(!u)return 0;auto s=u->stats;if(!s)return 0;auto r=StatCost(u->version,6);if(!r)return 0;return GetTotal(s,6<<16,reinterpret_cast<StatRecord*>(r));}
// Complete primary SUnitDmg.cpp483, independent current ExecuteEvents398940 argument role. No opaque combat/stat bodies reconstructed.
// 0x0000000140392FF0
int AddLife(Unit*u,int leech){if(leech<=0)return 0;if(Dead(u))return 0;if(Delayed(u))return 0;const int maximum=MaxLife(u);const int hp=Life(u);const int value=hp+leech<maximum?hp+leech:maximum;SetStat(u,6,value,0);if(value!=maximum)return leech;return maximum-hp;}
