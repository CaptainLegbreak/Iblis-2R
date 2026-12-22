// 0x00000001400CB0B0  refresh a unit's state effects and test whether it is out of range
#include "D2Assert.h"

struct StatList_1400CB0B0
{
    char padding[0x1C];
    int flags;                              // 0x1C
    char gap20[0xB30 - 0x20];
    unsigned int StatFlags[2];              // 0xB30
};

struct Unit
{
    int type;                               // 0x00
    char pad04[0x84];
    StatList_1400CB0B0* stats;              // 0x88
    char gap90[0x29];
    unsigned char bB9;                      // 0xB9
    char gapBA[0x1BD - 0xBA];
    unsigned char tableIndex;               // 0x1BD
};

struct Unit_1400CA380;
void sub_00000001400CA380(Unit_1400CA380* pUnit);   // 0x00000001400CA380
void sub_00000001401C1140(Unit* pUnit);   // 0x00000001401C1140
void sub_00000001401C6410(Unit* pUnit);   // 0x00000001401C6410
int sub_000000014028D2D0(Unit* unit, float fDistance, bool bFlag);   // 0x000000014028D2D0

struct D2DataTablesStrc { char padding[0x2D0]; int nStatesTxtRecordCount; };
struct D2DataTablesSlotStrc { D2DataTablesStrc* pDataTables; void* pUnused; };
extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141E14C40

struct Settings_077F30
{
    char pad0[0x18];
    float f18;
};
extern Settings_077F30* g_0000000141E11688;   // 0x0000000141E11688

static __forceinline bool CheckState_1400CB0B0(Unit* pUnit, int nState)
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

// 0x00000001400CB0B0
int sub_00000001400CB0B0(Unit* pUnit, bool bFlag)
{
    sub_00000001400CA380((Unit_1400CA380*)pUnit);
    pUnit->bB9 = 0;
    if (CheckState_1400CB0B0(pUnit, 13))
        sub_00000001401C1140(pUnit);
    if (CheckState_1400CB0B0(pUnit, 22))
        sub_00000001401C6410(pUnit);
    return sub_000000014028D2D0(pUnit, g_0000000141E11688->f18, bFlag) == 0;
}
