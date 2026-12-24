#include "D2Assert.h"
struct StatList;
struct Unit {
    char reserved[0x88];
    StatList* stats;
    char gap[0x12d];
    unsigned char tableIndex;
};
struct D2StatChangeEventStrc {
    Unit* unit;
    int stat;
    int amount;
};
void AddStat(unsigned char, StatList*, int, int, unsigned short); // 0x14020E2F0
struct Registry_140244490;
Registry_140244490* Events();   // 0x0000000140244490
void Notify(char* pTarget, const void* pEvent);   // 0x000000014006E4A0

// 0x14020E6B0
void sub_000000014020E6B0(Unit* unit, int stat, int amount)
{
    if (!amount) return;
    D2_ASSERT(unit);
    AddStat(unit->tableIndex, unit->stats, stat, amount, 0);
    if (amount > 0) {
        D2StatChangeEventStrc change = { unit, stat, amount };
        Notify(((char*)Events()) + 0x5c8, (const void*)(reinterpret_cast<const bool*>(&change)));
    }
}
