#include "D2Assert.h"

struct StatList;
struct Record_1400F94C0;
struct Unit {
    unsigned char reserved[0x88];
    StatList* stats;
    unsigned char padding[301];
    unsigned char tableIndex;
};
Record_1400F94C0* sub_00000001400F94C0(unsigned char, int); // 0x1400F94C0
struct StatRecord;
int sub_0000000140250F10(StatList*, int, StatRecord*); // 0x140250F10

// Complete actual StatsEx.cpp727/686 GetTotalStatValue/GetBaseStatValue boundaries.
int sub_0000000140250EA0(StatList*,int,StatRecord*); // 0x140250EA0
inline int Full(unsigned char version,StatList*stats,int stat,unsigned short layer){if(!stats)return 0;auto record=sub_00000001400F94C0(version,stat);if(!record)return 0;return sub_0000000140250F10(stats,(stat<<16)+layer,reinterpret_cast<StatRecord*>(record));}
inline int Base(unsigned char version,StatList*stats,int stat,unsigned short layer){if(!stats)return 0;auto record=sub_00000001400F94C0(version,stat);if(!record)return 0;return sub_0000000140250EA0(stats,(stat<<16)+layer,reinterpret_cast<StatRecord*>(record));}
// Actual StatsEx.cpp787 intermediate bonus boundary, including its own nullable-list contract.
inline int Bonus(unsigned char version,StatList*stats,int stat,unsigned short layer){if(!stats)return 0;return Full(version,stats,stat,layer)-Base(version,stats,stat,layer);}
// Non-original opaque record-view conversion matches the verified canonical getter/callee type names.
// Current Unit wrapper retains actual retail nonnull contract, as in exact254600.
// 0x140254690
int sub_0000000140254690(Unit*unit,int stat,unsigned short layer){D2_ASSERT(unit);return Bonus(unit->tableIndex,unit->stats,stat,layer);}
