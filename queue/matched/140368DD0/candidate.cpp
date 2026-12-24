#include "D2Assert.h"
struct Game
{
    char pad[0x106];
    unsigned char version;
};
struct Unit
{
    char pad[0x12c];
    int nTargetIndex;
};
struct Record_1401B7560
{
    char pad[0xa0];
    short nState;
};
struct Record_140180910
{
    char pad[0x36];
    short callback;
};
Record_1401B7560* sub_0000000140067390(unsigned char, int); // 0x140067390
Record_140180910* sub_0000000140180910(unsigned char, int); // 0x140180910
using Callback = void (*)(Game*, Unit*, int, int);
struct Tables_140368DD0
{
    char pad[0x298];
    int count;
};
struct Slot
{
    Tables_140368DD0* tables;
    void* unused;
};
// non-original: typed mapped-data view shares the native image-base anchor for the two observed data tables; no executable bytes modeled.
struct ImageData
{
    char pad[0x1572B90];
    Callback callbacks[191];
    char pad2[0x1D259C0 - 0x1572B90 - 191 * 8];
    Slot tables[4];
};
extern "C" ImageData __ImageBase;
// non-original: reconstructed exchange accessor retains the old nullable-unit field nTargetIndex for restoration.
inline unsigned int Exchange(Unit* unit, int nTargetIndex)
{
    if (!unit)
        return -1;
    int old = unit->nTargetIndex;
    unit->nTargetIndex = nTargetIndex;
    return old;
}
// 0x140368DD0
void sub_0000000140368DD0(Game* game, Unit* unit, int skill, int level, int nTargetIndex)
{
    if (skill <= 0)
        return;
    auto rec = sub_0000000140067390(game->version, skill);
    if (!rec)
        return;
    short state = rec->nState;
    if (state < 0)
        return;
    unsigned char version = game->version;
    D2_ASSERT(version >= 1 && version <= 3);
    if (state >= __ImageBase.tables[version].tables->count)
        return;
    auto staterec = sub_0000000140180910(version, state);
    if (!staterec || (unsigned short)staterec->callback > 190)
        return;
    if (!__ImageBase.callbacks[staterec->callback])
        return;
    int old = Exchange(unit, nTargetIndex);
    __ImageBase.callbacks[staterec->callback](game, unit, skill, level);
    if (unit)
        unit->nTargetIndex = old;
}
