struct D2UnitStrc;
struct D2PropertyStrc
{
    int nProperty;                          // 0x00
    int nLayer;                             // 0x04
    int nMin;                               // 0x08
    int nMax;                               // 0x0C
};

int sub_0000000140283810(D2UnitStrc* pItem, int nMin, int nMax);   // 0x0000000140283810
int sub_0000000140284430(unsigned char nVersion, int nType, D2UnitStrc* pUnit, D2UnitStrc* pItem, int nValue, int nStatId, int nApplyType, int nUnused, int nState, int nStatList, int nUnread);   // 0x0000000140284430
// iblis: differs the callers keep room for an eleventh argument, which the body never reads

// Rolls the property's value and adds it to one stat of the item.
// 0x00000001402863A0
int sub_00000001402863A0(unsigned char nVersion, int nType, D2UnitStrc* pUnit, D2UnitStrc* pItem, const D2PropertyStrc* pProperty, int nStatId, int nApplyType, int nState, int nStatList)
{
    const int nValue = sub_0000000140283810(pItem, pProperty->nMin, pProperty->nMax);
    // The last argument is never read, so what the original passed isn't known; the 0 stands for it.
    return sub_0000000140284430(nVersion, nType, pUnit, pItem, nValue, nStatId, nApplyType, 0, nState, nStatList, 0);
}
