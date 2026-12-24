#include "D2Assert.h"

struct Game
{
    char pad000[0x106];
    unsigned char version;                  // 0x106
};
struct Seed_1404388C0
{
    unsigned int nLow;                      // 0x00
    unsigned int nHigh;                     // 0x04
};
struct Unit
{
    int type;                              // 0x00
    int classId;                          // 0x04
    char pad08[0x20];
    Seed_1404388C0 pSeed;                   // 0x28
};
struct D2UnitStrc;
struct SlotState_14038CB80;
struct ModeChange
{
    int mode;                               // 0x00
    D2UnitStrc* unit;                       // 0x08
    Unit* target;                           // 0x10
    int x;                                  // 0x18
    int y;                                  // 0x1C
    unsigned char direction, event;         // 0x20
    unsigned short pad22;
    int velocity;                           // 0x24
    unsigned char distance, pad29;          // 0x28
    unsigned short pad2A;
};
struct Record_1400670E0 { char pad00[0x3D]; unsigned char nFlags; };
struct Linked_140067150 { char pad00[0xF0]; unsigned char nFlags; };
Record_1400670E0* sub_00000001400670E0(unsigned char nVersion, int nId);   // 0x00000001400670E0
Linked_140067150* sub_0000000140067150(unsigned char nVersion, int nIndex);   // 0x0000000140067150
void sub_000000014038CB80(D2UnitStrc* pUnit, int nSlot, SlotState_14038CB80* pState);   // 0x000000014038CB80
struct D2GameStrc;
void sub_000000014038C4A0(D2GameStrc*, ModeChange*, int); // 0x000000014038C4A0
void sub_00000001403D47E0(Game* game, Unit* unit, int delay);   // 0x1403D47E0
int sub_00000001403D5110(D2GameStrc* pGame, D2UnitStrc* pUnit, unsigned char nMaxDistance);   // 0x00000001403D5110

struct AiTick_1404388C0
{
    char pad00[0x10];
    Unit* pTarget;                          // 0x10
    char pad18[0xC];
    int bAlert;                             // 0x24
};

inline unsigned int Roll_1404388C0(Unit* unit)
{
    unsigned long long next = (unsigned long long)unit->pSeed.nLow * 0x6AC690C5ull + unit->pSeed.nHigh;
    unit->pSeed.nLow = (unsigned int)next;
    unit->pSeed.nHigh = (unsigned int)(next >> 32);
    return (unsigned int)next;
}

inline unsigned int RecordFlag_1404388C0(Game* game, Unit* unit, unsigned int nMask)
{
    Record_1400670E0* pRecord = sub_00000001400670E0(game->version, unit->classId);
    if (pRecord)
        return pRecord->nFlags & nMask;
    return 0;
}
inline unsigned int LinkedFlag_1404388C0(Game* game, Unit* unit, unsigned int nMask)
{
    Linked_140067150* pLinked = sub_0000000140067150(game->version, unit->classId);
    if (pLinked)
        return pLinked->nFlags & nMask;
    return 0;
}

// 0x00000001404388C0
void sub_00000001404388C0(Game* game, Unit* unit, AiTick_1404388C0* pTick)
{
    Unit* pTarget = pTick->pTarget;
    int bAlert = pTick->bAlert;
    D2_ASSERT(unit);
    if (bAlert && !RecordFlag_1404388C0(game, unit, 2) && LinkedFlag_1404388C0(game, unit, 0x10)) {
        ModeChange change;
        sub_000000014038CB80((D2UnitStrc*)unit, 4, (SlotState_14038CB80*)&change);
        change.target = pTarget;
        sub_000000014038C4A0((D2GameStrc*)game, &change, 1);
        return;
    }
    if ((int)(Roll_1404388C0(unit) % 100) < 20)
        sub_00000001403D5110((D2GameStrc*)game, (D2UnitStrc*)unit, 3);
    else
        sub_00000001403D47E0(game, unit, 10);
}
