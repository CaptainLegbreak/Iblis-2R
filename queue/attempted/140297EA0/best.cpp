#include "D2Assert.h"

struct D2DataTablesStrc
{
    char unk0x000[0x2D0];
    int n2D0;                               // 0x2D0
};

struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};

extern D2DataTablesSlotStrc g_0000000141E14C40[4];   // 0x0000000141E14C40

struct MonsterData_140297EA0
{
    char unk0x000[0x1C];
    int n1C;                                // 0x01C
    char unk0x020[0xB44 - 0x020];
    unsigned int dwFlags;                   // 0xB44
};

struct D2UnitStrc_140297EA0
{
    unsigned int dwUnitType;                // 0x000
    char unk0x004[0x88 - 0x004];
    MonsterData_140297EA0* pMonsterData;    // 0x088
    char unk0x090[0x1BD - 0x090];
    unsigned char nVersion;                 // 0x1BD
};

inline int GetFlag_140297EA0(D2UnitStrc_140297EA0* pUnit)
{
    MonsterData_140297EA0* pData = pUnit->pMonsterData;
    if (pData && pData->n1C < 0)
        return pData->dwFlags & 0x20000000;
    return 0;
}

// Whether a monster unit carries flag 0x20000000, checked only when the version's table value is above 189 and
// the unit's data has a negative value at +0x1C.
// 0x0000000140297EA0
bool sub_0000000140297EA0(D2UnitStrc_140297EA0* pUnit)
{
    if (!pUnit || pUnit->dwUnitType != 1)
        return false;

    unsigned char nVersion = pUnit->nVersion;
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return (g_0000000141E14C40[nVersion].pDataTables->n2D0 > 189 ? GetFlag_140297EA0(pUnit) : 0) != 0;
}
