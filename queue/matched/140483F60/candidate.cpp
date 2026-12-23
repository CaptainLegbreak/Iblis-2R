#include "D2Assert.h"

struct Game
{
    char pad000[0x106];
    unsigned char version;                  // 0x106
};
struct Seed_140483F60
{
    unsigned int nLow;                      // 0x00
    unsigned int nHigh;                     // 0x04
};
struct Unit
{
    int type;                              // 0x00
    int classId;                          // 0x04
    char pad08[0x20];
    Seed_140483F60 pSeed;                   // 0x28
};
struct D2UnitStrc;
struct SlotState_1403E5120;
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
struct Record_14006CAE0 { char pad00[0x3D]; unsigned char nFlags; };
struct Linked_14006CB50 { char pad00[0xF0]; unsigned char nFlags; };
Record_14006CAE0* sub_000000014006CAE0(unsigned char nVersion, int nId);   // 0x000000014006CAE0
Linked_14006CB50* sub_000000014006CB50(unsigned char nVersion, int nIndex);   // 0x000000014006CB50
void sub_00000001403E5120(D2UnitStrc* pUnit, int nSlot, SlotState_1403E5120* pState);   // 0x00000001403E5120
struct D2GameStrc;
void sub_00000001403E4A40(D2GameStrc*, ModeChange*, int); // 0x00000001403E4A40
void sub_000000014042C5B0(Game* game, Unit* unit, int delay);   // 0x14042C5B0
int sub_000000014042CEE0(D2GameStrc* pGame, D2UnitStrc* pUnit, unsigned char nMaxDistance);   // 0x000000014042CEE0

struct AiTick_140483F60
{
    char pad00[0x10];
    Unit* pTarget;                          // 0x10
    char pad18[0xC];
    int bAlert;                             // 0x24
};

inline unsigned int Roll_140483F60(Unit* unit)
{
    unsigned long long next = (unsigned long long)unit->pSeed.nLow * 0x6AC690C5ull + unit->pSeed.nHigh;
    unit->pSeed.nLow = (unsigned int)next;
    unit->pSeed.nHigh = (unsigned int)(next >> 32);
    return (unsigned int)next;
}

inline unsigned int RecordFlag_140483F60(Game* game, Unit* unit, unsigned int nMask)
{
    Record_14006CAE0* pRecord = sub_000000014006CAE0(game->version, unit->classId);
    if (pRecord)
        return pRecord->nFlags & nMask;
    return 0;
}
inline unsigned int LinkedFlag_140483F60(Game* game, Unit* unit, unsigned int nMask)
{
    Linked_14006CB50* pLinked = sub_000000014006CB50(game->version, unit->classId);
    if (pLinked)
        return pLinked->nFlags & nMask;
    return 0;
}

// 0x0000000140483F60
void sub_0000000140483F60(Game* game, Unit* unit, AiTick_140483F60* pTick)
{
    Unit* pTarget = pTick->pTarget;
    int bAlert = pTick->bAlert;
    D2_ASSERT(unit);
    if (bAlert && !RecordFlag_140483F60(game, unit, 2) && LinkedFlag_140483F60(game, unit, 0x10)) {
        ModeChange change;
        sub_00000001403E5120((D2UnitStrc*)unit, 4, (SlotState_1403E5120*)&change);
        change.target = pTarget;
        sub_00000001403E4A40((D2GameStrc*)game, &change, 1);
        return;
    }
    if ((int)(Roll_140483F60(unit) % 100) < 20)
        sub_000000014042CEE0((D2GameStrc*)game, (D2UnitStrc*)unit, 3);
    else
        sub_000000014042C5B0(game, unit, 10);
}
