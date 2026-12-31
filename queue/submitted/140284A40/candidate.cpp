// argument 11 of sub_0000000140284210 and of sub_0000000140284430 (counting this, where there is one): never read, so the link dropped it, and what the original passed isn't known; the 0 stands for it
#include "D2Assert.h"

struct D2UnitStrc;

struct D2PropertyStrc
{
    int nProperty;                          // 0x00
    int nLayer;                             // 0x04
    int nMin;                               // 0x08
    int nMax;                               // 0x0C
};

unsigned short sub_000000014022EFB0(D2UnitStrc* pItem);   // 0x000000014022EFB0
int sub_0000000140283810(D2UnitStrc* pItem, int nMin, int nMax);   // 0x0000000140283810
int sub_0000000140284430(unsigned char nVersion, int nType, D2UnitStrc* pUnit, D2UnitStrc* pItem, int nValue, int nStatId, int nApplyType, int bForceBase, int nState, int nStatList, int nUnused);   // 0x0000000140284430
// iblis: differs the same object, seen through the types this unit names
int sub_0000000140284210(unsigned char nVersion, int nType, D2UnitStrc* pUnit, D2UnitStrc* pItem, const D2PropertyStrc* pProperty, int nStatId, int nApplyType, int bForceBase, int nState, int nStatList, int nUnused);   // 0x0000000140284210
// iblis: differs the same object, seen through the types this unit names

// Gives an item the property's value in all four maximum resistances: one roll for all in newer item formats, else one each.
// After Iblis-Codex's ITEMMODS_AssignAllMaxResist.
// 0x0000000140284A40
int ITEMMODS_AssignAllMaxResist(unsigned char nVersion, int nType, D2UnitStrc* pUnit, D2UnitStrc* pItem, const D2PropertyStrc* pProperty, int nStatId, int nApplyType, int nState, int nStatList)
{
    if (sub_000000014022EFB0(pItem) >= 1)
    {
        D2_ASSERT(pProperty);
        const int nValue = sub_0000000140283810(pItem, pProperty->nMin, pProperty->nMax);
        sub_0000000140284430(nVersion, nType, pUnit, pItem, nValue, 40, nApplyType, 0, nState, nStatList, 0);
        sub_0000000140284430(nVersion, nType, pUnit, pItem, nValue, 42, nApplyType, 0, nState, nStatList, 0);
        sub_0000000140284430(nVersion, nType, pUnit, pItem, nValue, 44, nApplyType, 0, nState, nStatList, 0);
        sub_0000000140284430(nVersion, nType, pUnit, pItem, nValue, 46, nApplyType, 0, nState, nStatList, 0);
    }
    else
    {
        // non-original: the last argument is unused there, and link-time code generation dropped it
        sub_0000000140284210(nVersion, nType, pUnit, pItem, pProperty, 40, nApplyType, 0, nState, nStatList, 0);
        sub_0000000140284210(nVersion, nType, pUnit, pItem, pProperty, 42, nApplyType, 0, nState, nStatList, 0);
        sub_0000000140284210(nVersion, nType, pUnit, pItem, pProperty, 44, nApplyType, 0, nState, nStatList, 0);
        sub_0000000140284210(nVersion, nType, pUnit, pItem, pProperty, 46, nApplyType, 0, nState, nStatList, 0);
    }
    return nStatId;
}
