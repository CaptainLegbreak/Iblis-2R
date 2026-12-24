// Returns whether a player, monster or missile unit (other than the excluded one) has the 0x20000 flag set on its
// attached data, in data versions whose table count is above 0xD1 and when that data's +0x1C value is negative.
#include "D2Assert.h"

typedef unsigned char uint8_t;

struct D2DataTablesStrc
{
    char unk0x00[0x2D0];
    int nCount;                             // 0x2D0
};

struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};

extern D2DataTablesSlotStrc g_0000000141D259C0[4];   // 0x0000000141D259C0

struct Attached_14013EC10
{
    char unk0x00[0x1C];
    int n1C;                                // 0x1C
    char unk0x20[0xB48 - 0x20];
    unsigned int nFlags;                    // 0xB48
};

struct Unit_14013EC10
{
    int nUnitType;                          // 0x00
    char unk0x04[0x88 - 0x04];
    Attached_14013EC10* pAttached;          // 0x88
    char unk0x90[0x1BD - 0x90];
    uint8_t tableIndex;                     // 0x1BD
};

extern int g_0000000141DD2314;   // 0x0000000141DD2314
void* sub_000000014006B290(int nId);   // 0x000000014006B290

static __forceinline unsigned int GetFlag_14013EC10(Unit_14013EC10* pUnit)
{
    switch (pUnit->nUnitType)
    {
    case 0:
    case 1:
    case 3:
    {
        uint8_t nVersion = pUnit->tableIndex;
        D2_ASSERT(nVersion >= 1 && nVersion <= 3);
        if (g_0000000141D259C0[nVersion].pDataTables->nCount > 0xD1)
        {
            Attached_14013EC10* pAttached = pUnit->pAttached;
            if (pAttached && pAttached->n1C < 0)
                return pAttached->nFlags & 0x20000;
        }
        break;
    }
    }
    return 0;
}

// 0x000000014013EC10
bool sub_000000014013EC10(Unit_14013EC10* pUnit)
{
    bool bResult = false;
    if (pUnit && pUnit != sub_000000014006B290(g_0000000141DD2314))
        bResult = GetFlag_14013EC10(pUnit) != 0;
    return bResult;
}
