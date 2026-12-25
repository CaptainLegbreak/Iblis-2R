#include "D2Assert.h"

struct D2UnitStrc
{
    int nType;                              // 0x00
    int nRecord;                            // 0x04
};

struct D2PropertyStrc
{
    int nProperty;                          // 0x00
    int nLayer;                             // 0x04
    int nMin;                               // 0x08
    int nMax;                               // 0x0C
};

struct Record_140214DE0;
Record_140214DE0* sub_0000000140214DE0(unsigned char nVersion, unsigned int nIndex);   // 0x0000000140214DE0
int ITEMSIsA(void* pItem, int nItemType);   // 0x000000014022CD00
int sub_0000000140228C10(D2UnitStrc* pItem);   // 0x0000000140228C10
int sub_0000000140283810(D2UnitStrc* pItem, int nMin, int nMax);   // 0x0000000140283810
int sub_0000000140284430(unsigned char nVersion, int nType, D2UnitStrc* pUnit, D2UnitStrc* pItem, int nValue, int nStatId, int nApplyType, int nUnused, int nState, int nStatList, int nUnread);   // 0x0000000140284430
// iblis: differs the callers keep room for an eleventh argument, which the body never reads

// A record of the items table, with the damage it does in one hand and in two.
struct Item_140284EA0
{
    char aUnknown000[0x10F];
    unsigned char nMinOneHand;              // 0x10F
    unsigned char nOneHand;                 // 0x110
    char aUnknownNext[3];
    unsigned char nTwoHand;                 // 0x114
};

// Adds the property's value to a weapon's maximum damage, in one hand and in two as the weapon has them, and thrown where it can be.
// After Iblis-Codex's ITEMMODS_AssignMaxDamage.
// 0x0000000140284EA0
int ITEMMODS_AssignMaxDamage(unsigned char nVersion, int nType, D2UnitStrc* pUnit, D2UnitStrc* pItem, const D2PropertyStrc* pProperty, int nUnused, int nApplyType, int nState, int nStatList)
{
    // The last argument of 0x140284430 is never read, so what the original passed isn't known; the 0 stands for it.
    D2_ASSERT(pProperty);
    const int nValue = sub_0000000140283810(pItem, pProperty->nMin, pProperty->nMax);
    int nClass;
    if (pUnit && pUnit->nType == 4)
        nClass = pUnit->nRecord;
    else
    {
        nClass = -1;
        if (pItem)
            nClass = pItem->nRecord;
    }
    const Item_140284EA0* pRecord = reinterpret_cast<const Item_140284EA0*>(sub_0000000140214DE0(nVersion, nClass));
    if (!ITEMSIsA(pItem, 45) || pRecord->nOneHand || !pRecord->nTwoHand)
        sub_0000000140284430(nVersion, nType, pUnit, pItem, nValue, 22, nApplyType, 0, nState, nStatList, 0);
    if (!ITEMSIsA(pItem, 45) || pRecord->nTwoHand || !pRecord->nMinOneHand)   // the image tests the minimum here
        sub_0000000140284430(nVersion, nType, pUnit, pItem, nValue, 24, nApplyType, 0, nState, nStatList, 0);
    if (!ITEMSIsA(pItem, 45) || sub_0000000140228C10(pItem))
        sub_0000000140284430(nVersion, nType, pUnit, pItem, nValue, 160, nApplyType, 0, nState, nStatList, 0);
    return 1;
}
