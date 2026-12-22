#include "D2Assert.h"
struct StatList;
struct D2UnitStrc {
    char reserved[0x88];
    StatList* stats;
    char gap[0x12d];
    unsigned char tableIndex;
};
struct D2StatChangeEventStrc {
    D2UnitStrc* unit;
    int stat;
    int amount;
};
void AddStat(unsigned char, StatList*, int, int, unsigned short); // 0x140254130
char* Events(); // 0x14028B4C0
void Notify(char*, const bool*); // 0x1400780C0

// 0x1402544F0
void sub_00000001402544F0(D2UnitStrc* unit, int stat, int amount)
{
    if (!amount) return;
    D2_ASSERT(unit);
    AddStat(unit->tableIndex, unit->stats, stat, amount, 0);
    if (amount > 0) {
        D2StatChangeEventStrc change = { unit, stat, amount };
        Notify(Events() + 0x5c8, reinterpret_cast<const bool*>(&change));
    }
}
