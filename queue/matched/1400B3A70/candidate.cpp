// 0x00000001400B3A70  refresh a unit's state effects and test whether it is out of range
#include "D2Assert.h"

struct StatList_1400B3A70
{
    char padding[0x1C];
    int flags;                              // 0x1C
    char gap20[0xAF0 - 0x20];
    unsigned int StatFlags[2];              // 0xB30
};

struct Unit
{
    int type;                               // 0x00
    char pad04[0x84];
    StatList_1400B3A70* stats;              // 0x88
    char gap90[0x29];
    unsigned char bB9;                      // 0xB9
    char gapBA[0x1BD - 0xBA];
    unsigned char tableIndex;               // 0x1BD
};

struct Unit_1400B2DC0;
void sub_00000001400B2DC0(Unit_1400B2DC0* pUnit);   // 0x00000001400B2DC0
void sub_000000014017B1E0(Unit* pUnit);   // 0x000000014017B1E0
void sub_00000001401804C0(Unit* pUnit);   // 0x00000001401804C0
int sub_00000001402462A0(Unit* unit, float fDistance, bool bFlag);   // 0x00000001402462A0

struct D2DataTablesStrc { char padding[0x298]; int nStatesTxtRecordCount; };
struct D2DataTablesSlotStrc { D2DataTablesStrc* pDataTables; void* pUnused; };
extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141D259C0

struct Settings_077F30
{
    char pad0[0x18];
    float f18;
};
extern Settings_077F30* g_0000000141D22448;   // 0x0000000141D22448

static __forceinline bool CheckState_1400B3A70(Unit* pUnit, int nState)
{
    switch (pUnit->type)
    {
    case 0:
    case 1:
    case 3:
        break;
    default:
        return false;
    }
    unsigned char nVersion = pUnit->tableIndex;
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pDataTables->nStatesTxtRecordCount > nState && pUnit->stats && pUnit->stats->flags < 0 &&
           (pUnit->stats->StatFlags[nState >> 5] & (1u << (nState & 31)));
}

// 0x00000001400B3A70
int sub_00000001400B3A70(Unit* pUnit, bool bFlag)
{
    sub_00000001400B2DC0((Unit_1400B2DC0*)pUnit);
    pUnit->bB9 = 0;
    if (CheckState_1400B3A70(pUnit, 13))
        sub_000000014017B1E0(pUnit);
    if (CheckState_1400B3A70(pUnit, 22))
        sub_00000001401804C0(pUnit);
    return sub_00000001402462A0(pUnit, g_0000000141D22448->f18, bFlag) == 0;
}
