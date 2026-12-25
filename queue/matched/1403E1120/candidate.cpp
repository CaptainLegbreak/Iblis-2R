#include "D2Assert.h"

struct D2UnitStrc;

struct D2GameStrc
{
    char p000[0x104];
    unsigned char nSlot;                    // 0x104
    char p105[0x1];
    unsigned char nItemsTxtVersion;         // 0x106
    char p107[0x69];
    unsigned int dwGameFrame;               // 0x170
};

struct D2AiControlStrc
{
    char p000[0x60];
    D2GameStrc* pGame;                      // 0x060
    int dwOwnerGUIDEx;                      // 0x068
    int dwOwnerTypeEx;                      // 0x06C
};

struct D2MonsterDataStrc
{
    char p000[0x1A];
    unsigned short nTypeFlags;              // 0x01A
    char p01C[0x14];
    D2AiControlStrc* pAiControl;            // 0x030
};

struct StatList
{
    char p000[0x1C];
    int flags;                              // 0x01C
    char p020[0xAD0];
    unsigned int aBits[16];                 // 0xAF0
};

struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    int id;                                 // 0x008
    int mode;                               // 0x00C
    D2MonsterDataStrc* pMonsterData;        // 0x010
    char p018[0x70];
    StatList* stats;                        // 0x088
    char p090[0x94];
    unsigned int dwFlagEx;                  // 0x124
    unsigned int secondaryFlags;            // 0x128
    char p12C[0x91];
    unsigned char tableIndex;               // 0x1BD
};

struct D2DataTablesStrc
{
    char p000[0x298];
    int nFlagCount;                         // 0x298
};

struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};

extern D2DataTablesSlotStrc g_aDataTables[];   // 0x0000000141D259C0

inline D2DataTablesStrc* DATATBLS_GetDataTables(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pDataTables;
}

inline int DATATBLS_GetNumStates(unsigned char nVersion)
{
    return DATATBLS_GetDataTables(nVersion)->nFlagCount;
}

inline int UNITS_GetUnitType(D2UnitStrc* pUnit)
{
    if (!pUnit)
        return 6;
    return pUnit->dwUnitType;
}

inline int UNITS_GetAnimMode(D2UnitStrc* pUnit)
{
    if (!pUnit)
        return 0;
    return pUnit->mode;
}

inline int UNITS_GetClassId(D2UnitStrc* pUnit)
{
    if (!pUnit)
        return -1;
    return pUnit->dwClassId;
}

inline int UNITS_GetUnitId(D2UnitStrc* pUnit)
{
    if (!pUnit)
        return -1;
    return pUnit->id;
}

inline unsigned char UNITS_GetVersion(D2UnitStrc* pUnit)
{
    return pUnit->tableIndex;
}

inline int UNITS_CheckFlag(D2UnitStrc* pUnit, unsigned int dwFlag)
{
    if (!pUnit)
        return 0;
    return (pUnit->dwFlagEx & dwFlag) ? 1 : 0;
}

inline int UNITS_CheckFlagEx(D2UnitStrc* pUnit, unsigned int dwFlag)
{
    if (!pUnit)
        return 0;
    return (pUnit->secondaryFlags & dwFlag) ? 1 : 0;
}

// UnitIsDead
inline int UNITS_IsDead(D2UnitStrc* pUnit)
{
    if (!pUnit)
        return 1;
    if (UNITS_CheckFlag(pUnit, 0x10000))
        return 1;
    switch (UNITS_GetUnitType(pUnit))
    {
    case 1:
        switch (UNITS_GetAnimMode(pUnit))
        {
        case 0:
        case 12:
            return 1;
        }
        return 0;
    case 0:
        switch (UNITS_GetAnimMode(pUnit))
        {
        case 0:
        case 17:
            return 1;
        }
        return 0;
    }
    if (UNITS_CheckFlagEx(pUnit, 0x4000000))
        return 1;
    return 0;
}

// StatsCheckState
inline int STATLIST_CheckState(D2UnitStrc* pUnit, int nState)
{
    if (!pUnit)
        return 0;
    StatList* pStats = pUnit->stats;
    if (!pStats)
        return 0;
    if (!(pStats->flags & 0x80000000))
        return 0;
    if (nState < 0 || nState >= 0x1FF)
        return 0;
    return pStats->aBits[nState >> 5] & (1u << (nState & 31));
}

inline int STATES_CheckState(D2UnitStrc* pUnit, int nState)
{
    switch (UNITS_GetUnitType(pUnit))
    {
    case 0:
    case 1:
    case 3:
        break;
    default:
        return 0;
    }
    if (nState < 0 || nState >= DATATBLS_GetNumStates(UNITS_GetVersion(pUnit)))
        return 0;
    return STATLIST_CheckState(pUnit, nState);
}

struct Record_1400670E0
{
    char p000[0x3C];
    unsigned char aFlags[4];                // 0x03C
};
// The bit masks as the link knew them, so that their values end up in the code.
static const int g_aMasks[8] = { 1, 2, 4, 8, 16, 32, 64, 128 };
struct MonsterStats
{
    char p000[0xB];
    unsigned char nBaseWeaponClass;         // 0x00B
    char p00C[0xE4];
    unsigned char aFlags[4];                // 0x0F0
};
struct Unit_0000000140250240;
bool sub_0000000140250240(Unit_0000000140250240* pUnit);   // 0x0000000140250240
int STATLIST_GetUnitAlignment(D2UnitStrc* pUnit);   // 0x000000014020F240
Record_1400670E0* sub_00000001400670E0(unsigned char nVersion, int nId);   // 0x00000001400670E0
MonsterStats* UNITS_GetMonStats2TxtRecordFromMonsterId(unsigned char nVersion, int nId);   // 0x0000000140067150

inline int MONSTERS_IsDead(D2UnitStrc* pUnit)
{
    if (UNITS_GetUnitType(pUnit) != 1)
        return 0;
    switch (UNITS_GetAnimMode(pUnit))
    {
    case 0:
    case 12:
        return 1;
    }
    return 0;
}

inline unsigned short MONSTERUNIQUE_GetTypeFlags(D2UnitStrc* pUnit)
{
    if (!pUnit || pUnit->dwUnitType != 1)
        return 0;
    if (!pUnit->pMonsterData)
        return 0;
    return pUnit->pMonsterData->nTypeFlags;
}

inline bool MONSTERUNIQUE_IsSpecial(unsigned short nFlags, bool bMinions)
{
    if (nFlags & 0xF)
        return true;
    return bMinions && (nFlags & 0x10);
}

inline int MONSTERS_IsBoss(Record_1400670E0* pRecord, D2UnitStrc* pUnit)
{
    if (!pUnit || UNITS_GetUnitType(pUnit) != 1)
        return 0;
    if (!pRecord)
    {
        pRecord = sub_00000001400670E0(UNITS_GetVersion(pUnit), UNITS_GetClassId(pUnit));
        if (!pRecord)
            return 0;
    }
    return pRecord->aFlags[0] & g_aMasks[6];
}

inline int MONSTERS_CheckFlag2(unsigned char nVersion, int nClassId, int nFlag)
{
    MonsterStats* pRecord = UNITS_GetMonStats2TxtRecordFromMonsterId(nVersion, nClassId);
    if (!pRecord)
        return 0;
    return pRecord->aFlags[nFlag >> 3] & g_aMasks[nFlag & 7];
}

// Can this fresh monster be made a champion or a unique?
// 0x00000001403E1120
bool sub_00000001403E1120(D2UnitStrc* pUnit, unsigned short nFlags)
{
    if (UNITS_GetUnitType(pUnit) != 1)
        return false;
    if (nFlags & 0x400)
        return false;
    if (!(nFlags & 0x10))
        return false;
    if (MONSTERS_IsDead(pUnit))
        return false;
    if (!sub_0000000140250240(reinterpret_cast<Unit_0000000140250240*>(pUnit)))
        return false;
    if (STATLIST_GetUnitAlignment(pUnit))
        return false;
    if (MONSTERUNIQUE_IsSpecial(MONSTERUNIQUE_GetTypeFlags(pUnit), true))
        return false;
    if (nFlags & 0x1300)
        return false;
    if (MONSTERS_IsBoss(nullptr, pUnit))
        return false;

    const short nClassId = static_cast<short>(UNITS_GetClassId(pUnit));
    Record_1400670E0* pRecord = sub_00000001400670E0(UNITS_GetVersion(pUnit), nClassId);
    if (!pRecord || (pRecord->aFlags[3] & g_aMasks[7]))
        return false;
    if (!MONSTERS_CheckFlag2(UNITS_GetVersion(pUnit), nClassId, 2))
        return false;
    MonsterStats* pRecord2 = UNITS_GetMonStats2TxtRecordFromMonsterId(UNITS_GetVersion(pUnit), nClassId);
    if (!pRecord2 || !pRecord2->nBaseWeaponClass)
        return false;
    return true;
}
