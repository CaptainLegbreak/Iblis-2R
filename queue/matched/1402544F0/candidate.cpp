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
void sub_0000000140254130(unsigned char, StatList*, int, int, unsigned short); // 0x140254130
char* sub_000000014028B4C0(); // 0x14028B4C0
void sub_00000001400780C0(char*, const bool*); // 0x1400780C0

// 0x1402544F0
void sub_00000001402544F0(D2UnitStrc* unit, int stat, int amount)
{
    if (!amount) return;
    D2_ASSERT(unit);
    sub_0000000140254130(unit->tableIndex, unit->stats, stat, amount, 0);
    if (amount > 0) {
        D2StatChangeEventStrc change = { unit, stat, amount };
        sub_00000001400780C0(sub_000000014028B4C0() + 0x5c8, reinterpret_cast<const bool*>(&change));
    }
}
