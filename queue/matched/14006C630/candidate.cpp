#include "D2Assert.h"
struct Owner { int unk0; int nAct; };
struct Holder_1401F80B0
{
    void* unk0;
    Owner* pOwner;                          // 0x08
};
extern Holder_1401F80B0* g_0000000141C790A8;   // 0x0000000141C790A8
extern int g_0000000141E79240;   // 0x0000000141E79240
struct Unit_14006C630
{
    int dwUnitType;                         // 0x000
    char pad004[0x158 - 0x04];
    Unit_14006C630* pListNext;               // 0x158
};
struct UnitHashTable_140067470
{
    void* apFirst[128];                     // by the low seven bits of the id
};
extern UnitHashTable_140067470 g_0000000141DCF310[];   // 0x0000000141DCF310
extern UnitHashTable_140067470 g_0000000141DD0B10[];   // 0x0000000141DD0B10
struct Object_00000001400CFEA0;
void sub_00000001400CCD60(Object_00000001400CFEA0* pObject, int nFlags);   // 0x00000001400CCD60

inline int GetAct_14006C630()
{
    D2_ASSERT(g_0000000141C790A8);
    Owner* pOwner = g_0000000141C790A8->pOwner;
    return !pOwner ? 0 : pOwner->nAct;
}
__forceinline void UpdateObjects_14006C630(UnitHashTable_140067470* pTable)
{
    for (int i = 0; i < 128; ++i)
    {
        Unit_14006C630* pUnit = static_cast<Unit_14006C630*>(pTable->apFirst[i]);
        while (pUnit)
        {
            Unit_14006C630* pNext = pUnit->pListNext;
            D2_ASSERT(pUnit->dwUnitType == 2);
            sub_00000001400CCD60(reinterpret_cast<Object_00000001400CFEA0*>(pUnit), 0);
            pUnit = pNext;
        }
    }
}

// Sets every object up again when the act has changed.
// 0x000000014006C630
void sub_000000014006C630()
{
    const int nAct = GetAct_14006C630();
    if (nAct == g_0000000141E79240)
        return;
    g_0000000141E79240 = nAct;
    UpdateObjects_14006C630(&g_0000000141DCF310[2]);
    UpdateObjects_14006C630(&g_0000000141DD0B10[2]);
}
