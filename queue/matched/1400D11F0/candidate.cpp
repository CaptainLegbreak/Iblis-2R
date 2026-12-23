#include "D2Assert.h"
#include <cstring>

// MONSTER_CreateDeathMissiles (1.14d 0x004AFC10 in Source/D2Client/UNIT/Monster.cpp, body from Iblis-Codex), D2R form.

struct D2UnitStrc;
struct D2StatListStrc
{
    char p000[0x1C];
    int nFlags;                             // 0x01C
    char p020[0xB10];
    unsigned int aStates[8];                // 0xB30
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    char p008[0x80];
    D2StatListStrc* stats;                  // 0x088
    char p090[0x12D];
    unsigned char tableIndex;               // 0x1BD
};
struct D2DataTablesStrc
{
    char p000[0x2D0];
    int nStates;                            // 0x2D0
};
struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pTables;              // 0x00
    void* pUnused;                          // 0x08
};
extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141E14C40

struct D2MissileStrc
{
    unsigned int dwFlags;                   // 0x00
    D2UnitStrc* pOwner;                     // 0x08
    D2UnitStrc* pOrigin;                    // 0x10
    D2UnitStrc* pTarget;                    // 0x18
    int nMissile;                           // 0x20
    int nX;                                 // 0x24
    int nY;                                 // 0x28
    int nTargetX;                           // 0x2C
    int nTargetY;                           // 0x30
    int nGfxArg;                            // 0x34
    int nVelocity;                          // 0x38
    int nSkill;                             // 0x3C
    int nSkillLevel;                        // 0x40
    int nLoops;                             // 0x44
    char _unk0x48[0x20];                    // 0x48
    int castId;                            // 0x68
    char _unk0x6C[0x04];                    // 0x6C
    int nInitFunc;                          // 0x70
    int nInitArg;                           // 0x74
    char _unk0x78[0x20];                    // 0x78
};

struct MonStats2_1400D11F0
{
    char p00[0xB];
    unsigned char nHeight;                  // 0x0B
};

MonStats2_1400D11F0* sub_000000014006CB50(unsigned char nVersion, int nIndex);   // 0x000000014006CB50
// iblis: differs the same record under the type name this unit uses
void* sub_00000001401316E0(D2MissileStrc* pMissile, int nValue);   // 0x00000001401316E0

inline int GetType(const D2UnitStrc* pUnit)
{
    if (!pUnit)
        return 6;
    return pUnit->dwUnitType;
}

__forceinline D2DataTablesStrc* GetTables(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pTables;
}

inline D2StatListStrc* GetExtended(D2UnitStrc* pUnit)
{
    D2StatListStrc* pStatList = pUnit->stats;
    if (!pStatList)
        return nullptr;
    if (pStatList->nFlags >= 0)
        return nullptr;
    return pStatList;
}

inline int CheckState(D2UnitStrc* pUnit, int nState)
{
    switch (GetType(pUnit))
    {
    case 0:
    case 1:
    case 3:
        break;
    default:
        return 0;
    }
    if (nState >= GetTables(pUnit->tableIndex)->nStates)
        return 0;
    D2StatListStrc* pStatList = GetExtended(pUnit);
    if (!pStatList)
        return 0;
    const unsigned int nBits = pStatList->aStates[nState >> 5] & (1u << (nState & 31));
    return nBits != 0;
}

// Makes the missiles a monster leaves when it dies: the suicide explosions for a minion of the über bosses (unless
// it is frozen), else the death missile of its height and the ice-break smoke.
// 0x00000001400D11F0
void MONSTER_CreateDeathMissiles(D2UnitStrc* pUnit)
{
    if (GetType(pUnit) != 1)
        return;

    D2MissileStrc tMissile;
    if (CheckState(pUnit, 184) && !CheckState(pUnit, 1))
    {
        sub_000000014006CB50(pUnit->tableIndex, pUnit->dwClassId);
        memset(&tMissile, 0, sizeof(tMissile));
        tMissile.dwFlags = 0x2020;
        tMissile.pOwner = pUnit;
        tMissile.pOrigin = pUnit;
        tMissile.nSkillLevel = 1;
        tMissile.castId = -1;
        tMissile.nMissile = 0x1AB;
        sub_00000001401316E0(&tMissile, 0);
        tMissile.nMissile = 0x1AA;
        sub_00000001401316E0(&tMissile, 0);
        return;
    }

    const int nMissile = sub_000000014006CB50(pUnit->tableIndex, pUnit->dwClassId)->nHeight + 0x10F;
    memset(&tMissile, 0, sizeof(tMissile));
    tMissile.dwFlags = 0x2020;
    tMissile.pOwner = pUnit;
    tMissile.pOrigin = pUnit;
    tMissile.nSkillLevel = 1;
    tMissile.castId = -1;
    tMissile.nMissile = nMissile;
    sub_00000001401316E0(&tMissile, 0);
    tMissile.nMissile = 0x113;
    sub_00000001401316E0(&tMissile, 0);
}
