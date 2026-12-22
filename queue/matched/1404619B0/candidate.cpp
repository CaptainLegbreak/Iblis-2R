#include "D2Assert.h"
struct Game
{
    char pad[0x106];
    unsigned char tableIndex;
};
struct Unit;
struct Event;
struct StatList;
struct StatRecord;
struct Record_1400F94C0;
struct AI
{
    char pad[0x60];
    Game* game;
    int ownerId, ownerType;
};
struct MonsterData
{
    char pad[0x1A];
    unsigned char flags;
    char pad1B[0x1D];
    AI* ai;
};
struct Seed
{
    unsigned low, high;
};
struct Unit
{
    int type, classId, id, mode;
    MonsterData* data;
    char pad18[0x10];
    Seed seed;
    char pad30[0x58];
    StatList* stats;
    char pad90[0x50];
    Event* events;
    char padE8[0x3C];
    unsigned flags, flagsEx;
    int context;
    char pad130[0x8D];
    unsigned char tableIndex;
};
Unit* ServerUnit(Game*, int, int); // 0x00000001403772D0
// iblis: differs equivalent ordinary game/unit prefix pointers for actual generic unit lookup, full threeformals retained.
inline Unit* Owner(Unit* u)
{
    if (!u || u->type != 1)
        return nullptr;
    auto data = u->data;
    if (!data)
        return nullptr;
    auto ai = data->ai;
    if (!ai || !ai->game)
        return nullptr;
    return ServerUnit(ai->game, ai->ownerType, ai->ownerId);
}
// Complete primary AIGeneral.cpp509 minionowner operation, current x64 monsterdata/AI prefix views. No alternate callee contract.
inline unsigned Random(Seed* s)
{
    unsigned long long n = 0x6AC690C5ull * s->low + s->high;
    s->low = (unsigned)n;
    s->high = (unsigned)(n >> 32);
    return (unsigned)n;
}
struct Damage;
int Effective(Unit*, int, unsigned short); // 0x0000000140254600
struct Curse
{
    Unit* caster;
    Unit* target;
    int skill, level, duration, stat, value, state;
    void* callback;
};
StatList* ApplyCurse(Curse*); // 0x00000001403AEF40
// iblis: differs complete source-known48B D2Curse input; current callerconsumes actual returned RAX asStatList, unlike earlier weakunused-return voiddeclarations.
int STATLIST_SetStatValue(unsigned char, StatList*, int, int, unsigned short); // 0x0000000140254220
void sub_000000014027FE50(Unit*, const char*, int);              // 0x000000014027FE50
// iblis: differs its sub_ name, as the other callers declare it; only the first version of this unit called it Animation
extern char g_00000001415F6C40[];                                // 0x00000001415F6C40
// Actual primarySkillNec.cpp2785/005C6760 slow callback, exacttableordinal27. All48B realcurse fields, current retail animationthird0 retained (noargomission).
// 0x00000001404619B0
int sub_00000001404619B0(Game* game, int event, Unit* attacker, Unit* target, Damage* damage, int skill, int level, int context)
{
    if (!attacker || !target)
        return 0;
    const int slowInput = Effective(attacker, 150, 0);
    struct { int v; } slowHeld;   // non-original: a one-member struct decides the register
    slowHeld.v = slowInput;
    if (!slowHeld.v)
        return 0;
    int cap;
    if (target->type == 0)
        cap = 50;
    else if (target->type == 1)
    {
        auto monster = target->data;
        cap = monster && (monster->flags & 12) ? 50 : 90;
    }
    else
        return 0;
    int value = cap;
    if (slowHeld.v < value)
        value = slowHeld.v;
    Curse curse{};
    slowHeld.v = -value;
    curse.caster = attacker;
    curse.target = target;
    curse.skill = 0;
    curse.level = 1;
    curse.duration = 750;
    curse.stat = 67;
    curse.value = slowHeld.v;
    curse.state = 24;
    auto list = ApplyCurse(&curse);
    if (!list)
        return 0;
    STATLIST_SetStatValue(game->tableIndex, list, 68, slowHeld.v, 0);
    STATLIST_SetStatValue(game->tableIndex, list, 69, slowHeld.v, 0);
    sub_000000014027FE50(target, g_00000001415F6C40, 0);
    return 1;
}
