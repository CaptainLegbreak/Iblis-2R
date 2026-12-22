#include "D2Assert.h"
// Actual matched unit-style helper; private full body exposes genuine preserved registers.
struct Style_140377340
{
    int nValue;            // 0x00
    unsigned char nFirst;  // 0x04
    unsigned char nSecond; // 0x05
    unsigned char nThird;  // 0x06
};

struct Block_140377340
{
    char aHeader[0x14];      // 0x00
    Style_140377340 tStyle;  // 0x14
    char aRest[0x3C - 0x1C]; // 0x1C (0x3C bytes in all)
};

struct Data_140377340
{
    char pad0[0x30];
    unsigned char nFlags; // 0x30
    char pad31[0x78 - 0x31];
    Block_140377340 tBlock; // 0x78
};

struct Unit_140377340
{
    int nType; // 0x00
    char pad4[0x10 - 4];
    Data_140377340* pData; // 0x10
};

struct Defaults_140377340
{
    char pad0[0x101];
    unsigned char nThird; // 0x101
    char pad102[0x104 - 0x102];
    unsigned char nFirst; // 0x104
    char pad105;
    unsigned char nSecond; // 0x106
    char pad107;
    int nValue; // 0x108
};

static __declspec(noinline) Style_140377340 sub_0000000140377340(Defaults_140377340*, Unit_140377340*);
// The style for a unit: a type-1 unit whose data has flag 4 set uses its own, everything else the defaults.
// 0x0000000140377340
static Style_140377340 sub_0000000140377340(Defaults_140377340* pDefaults, Unit_140377340* pUnit)
{
    Style_140377340 tStyle;
    tStyle.nFirst = pDefaults->nFirst;
    tStyle.nThird = pDefaults->nThird;
    tStyle.nSecond = pDefaults->nSecond;
    tStyle.nValue = pDefaults->nValue;
    if (pUnit && pUnit->nType == 1 && pUnit->pData && (pUnit->pData->nFlags & 4))
    {
        Block_140377340 tBlock = pUnit->pData->tBlock;
        return tBlock.tStyle;
    }
    return tStyle;
}

struct Timer
{
    unsigned char type;
    char gap[3];
    int frame;
    char gap8[0x30];
    Timer* next;
};
struct MonsterRecord
{
    char gap[0x8A];
    unsigned char delay[3];
};
struct MonsterData
{
    MonsterRecord* record;
};
struct Stats
{
    char gap[0x1C];
    int flags;
    char gap20[0xB10];
    unsigned bits[8];
};
struct Unit : Unit_140377340
{
    char gap18[0x88 - 0x18];
    Stats* stats;
    char gap90[0x148 - 0x90];
    Timer* events;
    char gap150[0x1BD - 0x150];
    unsigned char tableIndex;
};
struct Game : Defaults_140377340
{
    char gap10C[0x170 - 0x10C];
    int frame;
};
struct ModeChange
{
    char gap[8];
    Unit* unit;
};
struct Bank
{
    char gap[0x2D0];
    int stateCount;
};
struct BankSlot
{
    Bank* bank;
    void* unknown;
};
extern BankSlot g_0000000141E14C40[4]; // 0x0000000141E14C40
// iblis: differs: complete source caller Unit/Game views; all physical arguments unchanged.
void sub_0000000140378920(Game*, Unit*, int);                          // 0x0000000140378920
void sub_0000000140336780(Game*, Unit*, int, unsigned, int, int, int); // 0x0000000140336780
// Event.cpp518 actual inlined earliest-positive frame traversal.
inline int GetEventFrame(Game*, Unit* unit, int type)
{
    Timer* timer = unit ? unit->events : nullptr;
    int frame = 0;
    while (timer)
    {
        Timer* next = timer->next;
        if (timer->type == type)
        {
            const int n = timer->frame;
            if (n > 0 && (n < frame || !frame))
                frame = n;
        }
        timer = next;
    }
    return frame;
}
// Actual state helper type guard/tableIndex table validation and extended-stat state mask.
inline int CheckState(Unit* unit, int state)
{
    if (unit)
    {
        switch (unit->nType)
        {
        case 0:
        case 1:
        case 3:
            unsigned char tableIndex = unit->tableIndex;
            D2_ASSERT(tableIndex >= 1 && tableIndex <= 3);
            if (state >= 0 && state < g_0000000141E14C40[tableIndex].bank->stateCount)
            {
                Stats* stats = unit->stats;
                if (stats && stats->flags < 0)
                    return (stats->bits[state / 32] & (1u << (state % 32))) != 0;
            }
            break;
        }
    }
    return 0;
}
// MonsterMode.cpp1672, source-identified callback mode1 in validated core table.

__forceinline int Body_(Game* game, ModeChange* change)
{
    Game* k_game = game;
    Unit* unit = change->unit;
    Style_140377340 style = sub_0000000140377340(k_game, unit);
    sub_0000000140378920(k_game, unit, 1);
    if (GetEventFrame(k_game, unit, 2) <= k_game->frame)
    {
        if (CheckState(unit, 21))
        {
            sub_0000000140336780(k_game, unit, 2, k_game->frame + 45, 0, 0, 0);
            return 1;
        }
        if (unit && unit->nType == 1 && unit->pData)
        {
            MonsterRecord*& record = *(MonsterRecord**)&game;
            record = reinterpret_cast<MonsterData*>(unit->pData)->record;
            if (record)
            {
                int delay;
                if (!style.nThird && !style.nValue)
                    delay = record->delay[0];
                else
                    delay = record->delay[style.nFirst];
                if (delay <= 0)
                    delay = 15;
                sub_0000000140336780(k_game, unit, 2, delay + k_game->frame, 0, 0, 0);
            }
        }
    }
    return 1;
}
// 0x00000001403E34A0
int sub_00000001403E34A0(Game* game, ModeChange* change)
{
    return Body_(game, change);
}
