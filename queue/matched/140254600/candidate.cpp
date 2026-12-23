#include "D2Assert.h"

struct StatList;
struct Record_1400F94C0;
struct D2UnitStrc {
    unsigned char reserved[0x88];
    StatList* stats;
    unsigned char padding[301];
    unsigned char tableIndex;
};
Record_1400F94C0* sub_00000001400F94C0(unsigned char, int); // 0x1400F94C0
struct StatRecord;
int GetTotal(StatList*, int, StatRecord*); // 0x140250F10

// Complete actual StatsEx.cpp727 GetTotalStatValue boundary (version is the retail data-set adaptation).
inline int STATLIST_GetTotalStatValue(unsigned char version,StatList*stats,int stat,unsigned short layer){
 if(!stats)return 0;
 auto record=sub_00000001400F94C0(version,stat);
 if(!record)return 0;
 // Non-original opaque view conversion: both canonical names denote this same item-stat-cost record.
 return GetTotal(stats,(stat<<16)+layer,reinterpret_cast<StatRecord*>(record));
}
// Actual StatsEx.cpp781 UnitGetItemStatOrSkillStatValue plus retail nonnull contract.
// 0x140254600
int STATLIST_UnitGetItemStatOrSkillStatValue(D2UnitStrc*unit,int stat,unsigned short layer){D2_ASSERT(unit);return STATLIST_GetTotalStatValue(unit->tableIndex,unit->stats,stat,layer);}
