#include "D2Assert.h"

typedef unsigned char uint8_t;

struct Record_14006CAE0
{
    char ab00[0x3C];                        // 0x00
    uint8_t nFlags;                         // 0x3C
    char ab3D[0x1FC - 0x3D];
};
Record_14006CAE0* sub_000000014006CAE0(uint8_t nVersion, int nId);   // 0x000000014006CAE0

struct D2DataTablesStrc
{
    char unk0x000[0xF98];
    int nMonStatsCount;                     // 0xF98
};
struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};
extern D2DataTablesSlotStrc g_aDataTables[];   // 0x0000000141E14C40

inline D2DataTablesStrc* DATATBLS_GetDataTables(uint8_t nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pDataTables;
}

struct MonsterData_140441CD0
{
    char unk0x00[0x1A];
    uint8_t nTypeFlag;                      // 0x1A
};

struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    char unk0x008[0x10 - 0x8];
    MonsterData_140441CD0* pMonsterData;    // 0x010
    char unk0x018[0xB2 - 0x18];
    unsigned short nB2;                     // 0x0B2
    char unk0x0B4[0xB8 - 0xB4];
    void* pB8;                              // 0x0B8
    char unk0x0C0[0x124 - 0xC0];
    unsigned int dwFlagEx;                  // 0x124
    char unk0x128[0x1BD - 0x128];
    uint8_t nVersion;                       // 0x1BD
};
void sub_00000001402AA2B0(D2UnitStrc* unit);   // 0x00000001402AA2B0

struct Game
{
    char unk0x000[0x106];
    uint8_t nVersion;                       // 0x106
};
void sub_000000014042C5B0(Game* game, D2UnitStrc* unit, int delay);   // 0x000000014042C5B0

struct AiState_140441CD0
{
    char unk0x00[0x38];
    unsigned short nFlags;                  // 0x38
};

struct AiTick_140441CD0
{
    AiState_140441CD0* pState;              // 0x00
    char unk0x08[0x10 - 0x08];
    int* pPending;                          // 0x10
    char unk0x18[0x20 - 0x18];
    unsigned int nCount;                    // 0x20
};

inline MonsterData_140441CD0* GetMonsterData_140441CD0(D2UnitStrc* pUnit)
{
    if (pUnit && pUnit->dwUnitType == 1)
        return pUnit->pMonsterData;
    return nullptr;
}

inline bool MONSTERUNIQUE_CheckMonTypeFlag(D2UnitStrc* pUnit, int nFlag)
{
    MonsterData_140441CD0* pMonsterData = GetMonsterData_140441CD0(pUnit);
    return pMonsterData && (pMonsterData->nTypeFlag & nFlag);
}

inline int MONSTERS_IsBoss(Record_14006CAE0* pMonStatsTxtRecord, D2UnitStrc* pUnit)
{
    if (!pMonStatsTxtRecord)
    {
        if (!pUnit || pUnit->dwUnitType != 1)
            return 0;
        pMonStatsTxtRecord = sub_000000014006CAE0(pUnit->nVersion, pUnit->dwClassId);
        if (!pMonStatsTxtRecord)
            return 0;
    }
    return pMonStatsTxtRecord->nFlags & 0x40;
}

// Puts a boss (or monster 250) into its special AI state once, when the AI tick has room and nothing pending.
// 0x0000000140441CD0
int sub_0000000140441CD0(Game* pGame, D2UnitStrc* pUnit, AiTick_140441CD0* pTick)
{
    int bBoss = MONSTERUNIQUE_CheckMonTypeFlag(pUnit, 8) || MONSTERS_IsBoss(nullptr, pUnit);
    int nClassId = pUnit ? pUnit->dwClassId : -1;
    short nId = -1;
    if (nClassId >= 0 && nClassId < DATATBLS_GetDataTables(pGame->nVersion)->nMonStatsCount)
        nId = (short)nClassId;
    if (nId != 250 && !bBoss)
        return 0;
    if (pTick->nCount >= 20 || !pTick->pPending || *pTick->pPending || (pTick->pState->nFlags & 0x10))
        return 0;
    D2_ASSERT(pUnit);
    pUnit->pB8 = nullptr;
    pUnit->nB2 = 0x11;
    sub_00000001402AA2B0(pUnit);
    pUnit->dwFlagEx |= 0x400;
    pTick->pState->nFlags |= 0x10;
    sub_000000014042C5B0(pGame, pUnit, 20);
    return 1;
}
