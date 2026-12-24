#include "D2Assert.h"
typedef unsigned char uint8_t;
struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    char aUnknown008[0x1BD - 0x008];
    uint8_t tableIndex;                     // 0x1BD
};
struct Record_1400670E0
{
    char aUnknown00[0x32];
    short nBaseId;                          // 0x32
    char aUnknown34[0x68 - 0x34];
    short nVelocity;                        // 0x68
};
Record_1400670E0* sub_00000001400670E0(uint8_t nVersion, int nId);   // 0x00000001400670E0
int sub_000000014024D2D0(D2UnitStrc* pUnit, int bIncludeDead);   // 0x000000014024D2D0
struct Unit;
bool sub_000000014023D130(Unit* pUnit, bool p1, bool p2, bool p3, bool p4);   // 0x000000014023D130
struct D2DataTablesStrc
{
    char unk0x00[0xF60];
    int nMonStatsTxtRecordCount;            // 0xF98
};
struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};
extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141D259C0

inline D2DataTablesStrc* GetTables_14006B850(uint8_t nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pDataTables;
}
inline int IsBaseId_14006B850(uint8_t nVersion, int nId, int nWanted)
{
    if (nId < 0 || nId >= GetTables_14006B850(nVersion)->nMonStatsTxtRecordCount)
        return 0;
    return (short)nId == nWanted;
}

inline uint8_t GetVersion_14006B850(D2UnitStrc* pUnit)
{
    if (!pUnit)
        return 0;
    return pUnit->tableIndex;
}

// Whether the player can use the corpse: a selectable corpse of a monster that passes the checks and isn't of base id 78.
// 0x000000014006B850
int sub_000000014006B850(D2UnitStrc* pPlayer, D2UnitStrc* pTarget)
{
    if (!pTarget)
        return 0;
    if (!sub_000000014024D2D0(pTarget, 0))
        return 0;
    if (!sub_00000001400670E0(pTarget->tableIndex, (short)pTarget->dwClassId)->nVelocity)
        return 0;
    if (!sub_000000014023D130((Unit*)pTarget, true, true, true, true))
        return 0;
    if (pTarget->dwUnitType != 1)
        return 0;
    int nId = pTarget->dwClassId;
    Record_1400670E0* pRecord = sub_00000001400670E0(pTarget->tableIndex, nId);
    if (pRecord)
        nId = pRecord->nBaseId;
    const uint8_t nVersion = GetVersion_14006B850(pPlayer);
    if (IsBaseId_14006B850(nVersion, nId, 78))
        return 0;
    return 1;
}
