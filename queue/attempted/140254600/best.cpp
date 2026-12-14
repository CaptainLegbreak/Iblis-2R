#include "D2Assert.h"

struct StatList;
struct StatRecord;
struct Unit {
    unsigned char reserved[0x88];
    StatList* stats;
    unsigned char padding[301];
    unsigned char tableIndex;
};
StatRecord* sub_00000001400F94C0(unsigned char, int); // 0x1400F94C0
int sub_0000000140250F10(StatList*, int, StatRecord*); // 0x140250F10

// Reads a unit's stat (id and layer); 0 when the unit has no stat list or the stat has no record.
// 0x140254600
int sub_0000000140254600(Unit* unit, int nStatId, unsigned short nLayer)
{
    D2_ASSERT(unit);
    StatList* stats = unit->stats;
    if (!stats)
        return 0;
    StatRecord* record = sub_00000001400F94C0(unit->tableIndex, nStatId);
    if (!record)
        return 0;
    return sub_0000000140250F10(stats, (nStatId << 16) + nLayer, record);
}
