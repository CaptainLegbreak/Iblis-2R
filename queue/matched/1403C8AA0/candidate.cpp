// Source: supported Codex SkillItem.cpp callback30 and SkillItem_005FD850 cast APIs.
// Positive identity: exact fixed skill-event table14164C5B0 ordinals20/21 plus full current flow.
#include "D2Assert.h"
struct Game
{
    char gap[0x106];
    unsigned char tableIndex;
};
struct StatList;
struct Seed
{
    unsigned low, high;
};
struct D2UnitStrc
{
    int type;
    char gap4[0x24];
    Seed pSeed;
    char gap30[0x58];
    StatList* stats;
    char gap90[0x94];
    unsigned flags, flagsEx, context;
    char gap130[0x8d];
    unsigned char tableIndex;
};
struct Damage
{
    unsigned hitFlags;
    unsigned short resultFlags;
};
struct Record_1401B7560
{
    char gap[0x27];
    unsigned char itemTargetFlags;
    char tail[0x2ec - 0x28];
};
struct D2DataTablesStrc
{
    char gap[0x14f0];
    int skillShift, skillMask;
};
struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;
    void* unused;
};
extern D2DataTablesSlotStrc g_aDataTables[4];                      // 0x0000000141E14C40
int STATLIST_UnitGetItemStatOrSkillStatValue(D2UnitStrc*, int, unsigned short);        // 0x0000000140254600
Record_1401B7560* sub_000000014006CD90(unsigned char, int);        // 0x000000014006CD90
int sub_000000014027DA70(D2UnitStrc*);                             // 0x000000014027DA70
int sub_000000014027DAD0(D2UnitStrc*);                             // 0x000000014027DAD0
int sub_000000014046AEC0(D2UnitStrc*, int, int, D2UnitStrc*, int); // 0x000000014046AEC0
int sub_000000014046B0D0(D2UnitStrc*, int, int, int, int, int);    // 0x000000014046B0D0
// Partial read-only views of proved retail versioned encoding/record fields.
__forceinline D2DataTablesStrc* Data(unsigned char version)
{
    D2_ASSERT(version >= 1 && version <= 3);
    return g_aDataTables[version].pDataTables;
}
inline unsigned Roll(Seed* s)
{
    unsigned long long n = 0x6ac690c5ull * s->low + s->high;
    s->low = (unsigned)n;
    s->high = (unsigned)(n >> 32);
    return (unsigned)n;
}
// Non-original semantic wrappers for the retail scoped item-trigger flag, which surrounds opaque ordinary casts.
// No cast/network helper body is reconstructed. Position snapshots retain the source's normal right-to-left argument evaluation.
inline void CastTarget(D2UnitStrc* actor, int id, int level, D2UnitStrc* target, int effect)
{
    actor->flagsEx |= 0x10000000;
    sub_000000014046AEC0(actor, id, level, target, effect);
    actor->flagsEx &= ~0x10000000u;
}
inline void CastCurrentPosition(D2UnitStrc* actor, int id, int level, int effect)
{
    actor->flagsEx |= 0x10000000;
    int y = sub_000000014027DAD0(actor);
    int x = sub_000000014027DA70(actor);
    sub_000000014046B0D0(actor, id, level, x, y, effect);
    actor->flagsEx &= ~0x10000000u;
}

// A skill event callback: on a hit result, rolls the item's chance and casts the encoded skill at the target or in place.
// 0x00000001403C8AA0
int sub_00000001403C8AA0(Game* game, int event, D2UnitStrc* attacker, D2UnitStrc* pTarget, Damage* damage, int skillId,
                         int skillLevel)
{ D2UnitStrc* k_attacker = attacker;
    if (!k_attacker)
        return 0;
    const int chance =
        STATLIST_UnitGetItemStatOrSkillStatValue(k_attacker, static_cast<unsigned>(skillId) >> 16, static_cast<unsigned short>(skillId));
    if (chance <= 0)
        return 0;
    auto data = Data(game->tableIndex);
    const int layer = static_cast<unsigned short>(skillId);
    int& triggeredId = *(int*)&attacker; triggeredId = layer >> data->skillShift;
    struct { int v; } tLevel = {(int)(layer & data->skillMask)};
    int& triggeredLevel = tLevel.v;
    if (!damage || !(damage->resultFlags & 4))
        return 0;
    if ((int)(Roll(&k_attacker->pSeed) % 100) >= chance)
        return 0;
    if (!sub_000000014006CD90(game->tableIndex, triggeredId))
        return 0;
    D2UnitStrc* target = pTarget;
    if (!target)
        CastCurrentPosition(k_attacker, triggeredId, triggeredLevel, 0);
    else
        CastTarget(k_attacker, triggeredId, triggeredLevel, target, 0);
    return 1;
}
