#include "D2Assert.h"
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

struct StatList_1402D5460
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
    StatList_1402D5460* pStatListEx;        // 0x88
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
extern D2DataTablesSlotStrc g_0000000141D259C0[4];   // 0x0000000141D259C0

struct Triple_140298E50
{
    void* p00;
    void* p08;
    void* p10;
};

int sub_00000001402385C0(D2UnitStrc* pUnit, unsigned char nMode, int bFlag);   // 0x00000001402385C0
void sub_0000000140298E50(unsigned char nKind, unsigned int nValue, void* pContext, Triple_140298E50* pOut);   // 0x0000000140298E50

struct Context_1402D5460
{
    unsigned char aUnknown000[0x106];
    unsigned char nKind;                    // 0x106
};

struct Owner_1402D5460
{
    D2UnitStrc** ppUnit;                    // 0x00
    Context_1402D5460** ppContext;          // 0x08
};

static __forceinline int CheckState_1402D5460(D2UnitStrc* pUnit, int nState)
{
    _ReadWriteBarrier();
    unsigned char nVersion = pUnit->nDataTablesVersion;
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    if (g_0000000141D259C0[nVersion].pDataTables->nStatesTxtRecordCount > nState)
    {
        StatList_1402D5460* pStatList = pUnit->pStatListEx;
        if (pStatList && pStatList->nFlags < 0)
            return (pStatList->aStateFlags[nState >> 5] & (1u << (nState & 31))) != 0;
    }
    return 0;
}

// Fills the result for the owner's player unit, unless it is in state 186 or state 7.
// 0x00000001402D5460
Triple_140298E50* sub_00000001402D5460(Owner_1402D5460* pThis, Triple_140298E50* pOut)
{
    pOut->p00 = nullptr;
    pOut->p08 = nullptr;
    pOut->p10 = nullptr;
    D2UnitStrc* pUnit = *pThis->ppUnit;
    if (pUnit && pUnit->nUnitType == 0 && !CheckState_1402D5460(pUnit, 186) && !CheckState_1402D5460(pUnit, 7))
    {
        int nValue = sub_00000001402385C0(pUnit, 0, (*pThis->ppContext)->nKind != 1);
        Context_1402D5460* pContext = *pThis->ppContext;
        sub_0000000140298E50(pContext->nKind, nValue, pContext, pOut);
    }
    return pOut;
}
