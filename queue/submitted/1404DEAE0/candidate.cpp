#include "D2Assert.h"

struct D2UnitStrc
{
    int nType;                              // 0x000
    int nClassId;                            // 0x004
    char a008[0x1B5];
    unsigned char nDataSet;                 // 0x1BD
};
struct D2StatesTxt
{
    char a00[0x40];
    unsigned int nBits;                     // 0x40
};
struct D2StateIdVector
{
    short* pData;                           // 0x00
    unsigned long long nSize;               // 0x08

    short* begin() const { return pData; }
    short* end() const { return pData + nSize; }
};
struct D2DataTablesStrc
{
    char a000[0x290];
    D2StatesTxt* pStatesTxt;                // 0x290
    unsigned long long nStatesTxtCount;     // 0x298
    char a2A0[0x4C8 - 0x2A0];
    D2StateIdVector tMaskStates;            // 0x4C8
};
struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused08;                        // 0x08
};
extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141D259C0

struct Unit;
struct Inventory;
void* sub_0000000140236970(Unit* pUnitArg);   // 0x0000000140236970
Unit* sub_000000014023FBB0(Inventory* p);   // 0x000000014023FBB0
int sub_0000000140255C50(D2UnitStrc* unit);   // 0x0000000140255C50
unsigned int STATES_CheckState(D2UnitStrc* pUnit, int nState);   // 0x0000000140255660

enum class Entity : unsigned int {};
struct Registry_1404DA110;
struct Node_1408BC4F0;
struct Component_1404DD2E0
{
    Node_1408BC4F0* pNode;                  // 0x00
};
void* sub_000000014066B4D0();   // 0x000000014066B4D0
Component_1404DD2E0* sub_00000001404DD2E0(Registry_1404DA110* pRegistry, Entity nEntity);   // 0x00000001404DD2E0
struct sub_00000001400360C0_StringData;
struct Shared_1415269A0;
extern Shared_1415269A0* g_0000000141D27708;   // 0x0000000141D27708
void sub_00000001408E0E50(Node_1408BC4F0* pNode, sub_00000001400360C0_StringData** pName, unsigned int nValue);   // 0x00000001408E0E50

__forceinline D2DataTablesSlotStrc* GetSlot(unsigned char nDataSet)
{
    D2_ASSERT(nDataSet >= 1 && nDataSet <= 3);
    return &g_aDataTables[nDataSet];
}
__forceinline D2DataTablesStrc* Tables(const D2DataTablesSlotStrc* p) { return p->pDataTables; }
__forceinline D2StatesTxt* GetState(unsigned char nDataSet, int nState)
{
    if (nState >= 0 && (unsigned long long)nState < Tables(GetSlot(nDataSet))->nStatesTxtCount)
        return &Tables(GetSlot(nDataSet))->pStatesTxt[nState];
    return 0;
}

// The effect bits, kept in a struct of their own.
struct EffectMask_1404DEAE0
{
    unsigned int nBits;                     // 0x00
};

// Tells the model of entity nEntity which weapon and state effects the unit has.
// 0x00000001404DEAE0
void sub_00000001404DEAE0(void* pThis, Entity nEntity, D2UnitStrc* pUnit)
{
    EffectMask_1404DEAE0 tMask = { 0 };
    if (pUnit)
    {
        if (pUnit->nType == 0)
        {
            Inventory* const pInventory = (Inventory*)sub_0000000140236970((Unit*)pUnit);
            if (pInventory && sub_000000014023FBB0(pInventory))
            {
                tMask.nBits = sub_0000000140255C50(pUnit);
                if (tMask.nBits == 0)
                    tMask.nBits = pUnit->nClassId == 7 ? 8 : 0;
            }
        }
        else
        {
            const unsigned char nDataSet = pUnit->nDataSet;
            for (const short nState : Tables(GetSlot(nDataSet))->tMaskStates)
            {
                D2StatesTxt* const pState = GetState(nDataSet, nState);
                if (pState && STATES_CheckState(pUnit, nState))
                    tMask.nBits |= pState->nBits;
            }
        }
    }

    void* const pRegistry = sub_000000014066B4D0();
    Component_1404DD2E0* const p = sub_00000001404DD2E0(static_cast<Registry_1404DA110*>(pRegistry), nEntity);
    if (p && p->pNode)
        sub_00000001408E0E50(p->pNode, reinterpret_cast<sub_00000001400360C0_StringData**>(&g_0000000141D27708), tMask.nBits);
}
