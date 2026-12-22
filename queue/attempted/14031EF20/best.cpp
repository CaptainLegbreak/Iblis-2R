#include "D2Assert.h"
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

struct StatList_14031EF20
{
    char aUnknown00[0x1C];
    int nFlags;                             // 0x1C
    char aUnknown20[0xB30 - 0x20];
    unsigned int aStateFlags[8];            // 0xB30
};

struct D2UnitStrc
{
    int nUnitType;                          // 0x00
    char aUnknown04[0x84];
    StatList_14031EF20* pStatListEx;        // 0x88
    char aUnknown90[0x1BD - 0x90];
    unsigned char nDataTablesVersion;       // 0x1BD
};

struct D2DataTablesStrc
{
    char aUnknown00[0x2D0];
    int nStatesTxtRecordCount;              // 0x2D0
};
struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;
    void* pUnused;
};
extern D2DataTablesSlotStrc g_0000000141E14C40[4];   // 0x0000000141E14C40

struct Triple_1402E2DC0
{
    void* p00;
    void* p08;
    void* p10;
};

int sub_000000014027F560(D2UnitStrc* pUnit, unsigned char nMode, int bFlag);   // 0x000000014027F560
void sub_00000001402E2DC0(unsigned char nKind, unsigned int nValue, void* pContext, Triple_1402E2DC0* pOut);   // 0x00000001402E2DC0

struct Context_14031EF20
{
    unsigned char aUnknown000[0x106];
    unsigned char nKind;                    // 0x106
};

struct Owner_14031EF20
{
    D2UnitStrc** ppUnit;                    // 0x00
    Context_14031EF20** ppContext;          // 0x08
};

static __forceinline int CheckState_14031EF20(D2UnitStrc* pUnit, int nState)
{
    _ReadWriteBarrier();
    unsigned char nVersion = pUnit->nDataTablesVersion;
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    if (g_0000000141E14C40[nVersion].pDataTables->nStatesTxtRecordCount > nState)
    {
        StatList_14031EF20* pStatList = pUnit->pStatListEx;
        if (pStatList && pStatList->nFlags < 0)
            return (pStatList->aStateFlags[nState >> 5] & (1u << (nState & 31))) != 0;
    }
    return 0;
}

// Fills the result for the owner's player unit, unless it is in state 186 or state 7.
// 0x000000014031EF20
Triple_1402E2DC0* sub_000000014031EF20(Owner_14031EF20* pThis, Triple_1402E2DC0* pOut)
{
    pOut->p00 = nullptr;
    pOut->p08 = nullptr;
    pOut->p10 = nullptr;
    D2UnitStrc* pUnit = *pThis->ppUnit;
    if (pUnit && pUnit->nUnitType == 0 && !CheckState_14031EF20(pUnit, 186) && !CheckState_14031EF20(pUnit, 7))
    {
        int nValue = sub_000000014027F560(pUnit, 0, (*pThis->ppContext)->nKind != 1);
        Context_14031EF20* pContext = *pThis->ppContext;
        sub_00000001402E2DC0(pContext->nKind, nValue, pContext, pOut);
    }
    return pOut;
}
