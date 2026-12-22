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
struct Record_1401B75D0
{
    char pad[0x36];
    short callback;
};
Record_1401B7560* sub_000000014006CD90(unsigned char, int); // 0x14006CD90
Record_1401B75D0* sub_00000001401B75D0(unsigned char, int); // 0x1401B75D0
using Callback = void (*)(Game*, Unit*, int, int);
struct Tables_1403B4B00
{
    char pad[0x2d0];
    int count;
};
struct Slot
{
    Tables_1403B4B00* tables;
    void* unused;
};
// non-original: typed mapped-data view shares the native image-base anchor for the two observed data tables; no executable bytes modeled.
struct ImageData
{
    char pad[0x164c9f0];
    Callback callbacks[191];
    char pad2[0x1e14c40 - 0x164c9f0 - 191 * 8];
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
// 0x1403B4B00
void sub_00000001403B4B00(Game* game, Unit* unit, int skill, int level, int nTargetIndex)
{
    if (skill <= 0)
        return;
    auto rec = sub_000000014006CD90(game->version, skill);
    if (!rec)
        return;
    short state = rec->nState;
    if (state < 0)
        return;
    unsigned char version = game->version;
    D2_ASSERT(version >= 1 && version <= 3);
    if (state >= __ImageBase.tables[version].tables->count)
        return;
    auto staterec = sub_00000001401B75D0(version, state);
    if (!staterec || (unsigned short)staterec->callback > 190)
        return;
    if (!__ImageBase.callbacks[staterec->callback])
        return;
    int old = Exchange(unit, nTargetIndex);
    __ImageBase.callbacks[staterec->callback](game, unit, skill, level);
    if (unit)
        unit->nTargetIndex = old;
}
