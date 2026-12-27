#include "D2Assert.h"

typedef unsigned char uint8_t;

struct Record_1400670E0
{
    char ab00[0x3C];                        // 0x00
    uint8_t nFlags3C;                       // 0x3C
    char ab3D[0x1FC - 0x3D];
};
Record_1400670E0* sub_00000001400670E0(uint8_t nVersion, int nId);   // 0x00000001400670E0

struct D2DataTablesStrc
{
    char unk0x000[0xF60];
    int nMonStatsCount;                     // 0xF60
};
struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};
extern D2DataTablesSlotStrc g_aDataTables[];   // 0x0000000141D259C0

inline D2DataTablesStrc* DATATBLS_GetDataTables(uint8_t nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pDataTables;
}

struct MonsterData_1403F6690
{
    char unk0x00[0x1A];
    uint8_t nTypeFlag;                      // 0x1A
};

struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    char unk0x008[0x10 - 0x8];
    MonsterData_1403F6690* pMonsterData;    // 0x010
    char unk0x018[0xB2 - 0x18];
    unsigned short nSoundId;                     // 0x0B2
    char unk0x0B4[0xB8 - 0xB4];
    void* pB8;                              // 0x0B8
    char unk0x0C0[0x124 - 0xC0];
    unsigned int dwFlagEx;                  // 0x124
    char unk0x128[0x1BD - 0x128];
    uint8_t nVersion;                       // 0x1BD
};
void sub_0000000140262540(D2UnitStrc* unit);   // 0x0000000140262540

struct Game
{
    char unk0x000[0x106];
    uint8_t nVersion;                       // 0x106
};
void sub_00000001403D47E0(Game* game, D2UnitStrc* unit, int delay);   // 0x00000001403D47E0

struct AiState_1403F6690
{
    char unk0x00[0x38];
    unsigned short nFlags;                  // 0x38
};

struct AiTick_1403F6690
{
    AiState_1403F6690* pState;              // 0x00
    char unk0x08[0x10 - 0x08];
    D2UnitStrc* pTarget;                        // 0x10
    char unk0x18[0x20 - 0x18];
    unsigned int nCount;                    // 0x20
};

inline int UnitGetType(D2UnitStrc* pUnit)
{
    if (!pUnit)
        return 6;
    return pUnit->dwUnitType;
}

inline MonsterData_1403F6690* GetMonsterData_1403F6690(D2UnitStrc* pUnit)
{
    if (UnitGetType(pUnit) == 1)
        return pUnit->pMonsterData;
    return nullptr;
}

inline bool MONSTERUNIQUE_CheckMonTypeFlag(D2UnitStrc* pUnit, int nFlag)
{
    MonsterData_1403F6690* pMonsterData = GetMonsterData_1403F6690(pUnit);
    if (!pMonsterData)
        return false;
    if (pMonsterData->nTypeFlag & nFlag)
        return true;
    return false;
}

inline int MONSTERS_IsBoss(Record_1400670E0* pMonStatsTxtRecord, D2UnitStrc* pUnit)
{
    if (!pMonStatsTxtRecord)
    {
        if (UnitGetType(pUnit) != 1)
            return 0;
        pMonStatsTxtRecord = sub_00000001400670E0(pUnit->nVersion, pUnit->dwClassId);
        if (!pMonStatsTxtRecord)
            return 0;
    }
    return pMonStatsTxtRecord->nFlags3C & 0x40;
}

inline int UnitGetClass(D2UnitStrc* pUnit)
{
    if (!pUnit)
        return -1;
    return pUnit->dwClassId;
}

inline short MONSTERS_ValidateClassId(uint8_t nVersion, int nClassId)
{
    if (nClassId < 0 || nClassId >= DATATBLS_GetDataTables(nVersion)->nMonStatsCount)
        return -1;
    return (short)nClassId;
}

// Puts a boss (or monster 250) into its special AI state once, when the AI tick is early and its target is a player.
// 0x00000001403F6690
int sub_00000001403F6690(Game* pGame, D2UnitStrc* pUnit, AiTick_1403F6690* pTick)
{
    int bBoss = !MONSTERUNIQUE_CheckMonTypeFlag(pUnit, 8) && !MONSTERS_IsBoss(nullptr, pUnit) ? 0 : 1;
    if (MONSTERS_ValidateClassId(pGame->nVersion, UnitGetClass(pUnit)) == 250)
        bBoss = 1;
    if (!bBoss)
        return 0;
    if (pTick->nCount >= 20 || UnitGetType(pTick->pTarget) != 0 || (pTick->pState->nFlags & 0x10))
        return 0;
    D2_ASSERT(pUnit);
    pUnit->pB8 = nullptr;
    pUnit->nSoundId = 0x11;
    sub_0000000140262540(pUnit);
    pUnit->dwFlagEx |= 0x400;
    pTick->pState->nFlags |= 0x10;
    sub_00000001403D47E0(pGame, pUnit, 20);
    return 1;
}
