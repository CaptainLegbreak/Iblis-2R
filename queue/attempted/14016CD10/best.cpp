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

extern D2DataTablesSlotStrc g_0000000141E14C40[4];   // 0x0000000141E14C40

struct Attached_14016CD10
{
    char unk0x00[0x1C];
    int n1C;                                // 0x1C
    char unk0x20[0xB48 - 0x20];
    unsigned int nFlags;                    // 0xB48
};

struct Unit_14016CD10
{
    int nUnitType;                          // 0x00
    char unk0x04[0x88 - 0x04];
    Attached_14016CD10* pAttached;          // 0x88
    char unk0x90[0x1BD - 0x90];
    uint8_t tableIndex;                     // 0x1BD
};

extern int g_0000000141EBE5EC;   // 0x0000000141EBE5EC
void* sub_0000000140073B10(int nId);   // 0x0000000140073B10

static __forceinline unsigned int GetFlag_14016CD10(Unit_14016CD10* pUnit)
{
    switch (pUnit->nUnitType)
    {
    case 0:
    case 1:
    case 3:
    {
        uint8_t nVersion = pUnit->tableIndex;
        D2_ASSERT(nVersion >= 1 && nVersion <= 3);
        if (g_0000000141E14C40[nVersion].pDataTables->nCount > 0xD1)
        {
            Attached_14016CD10* pAttached = pUnit->pAttached;
            if (pAttached && pAttached->n1C < 0)
                return pAttached->nFlags & 0x20000;
        }
        break;
    }
    }
    return 0;
}

// 0x000000014016CD10
bool sub_000000014016CD10(Unit_14016CD10* pUnit)
{
    bool bResult = false;
    if (pUnit && pUnit != sub_0000000140073B10(g_0000000141EBE5EC))
        bResult = GetFlag_14016CD10(pUnit) != 0;
    return bResult;
}
