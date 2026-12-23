// iblis: std:c++17
struct Element_0000000140548120;
struct Item_1405977A0;
Item_1405977A0* sub_00000001405977A0(Item_1405977A0* pThis, Item_1405977A0* pOther);   // 0x00000001405977A0
void sub_0000000140548120(Element_0000000140548120 *, Element_0000000140548120 *);   // 0x0000000140548120

// Lifted from the image's own code with Ghidra's decompiler, its shape then found by search: names and types are inferred.
// 0x000000014057B3A0
void* sub_000000014057B3A0(long long *pObject, void* pArg2, void* pArg3)
{
    long long nValue1;
    long long nValue2;
    void* pValue1;
    void* pValue2;

    if (pArg2 == pArg3)
    {
        return pArg3;
    }
    nValue1 = pObject[1];
    nValue2 = *pObject;
    pValue1 = (void* )(nValue1 * 0x130 + nValue2);
    pValue2 = pArg2;
    if (pArg3 != pValue1)
    {
        do
        {
            sub_00000001405977A0((Item_1405977A0*)pValue2, (Item_1405977A0*)pArg3);
            pValue2 = (void* )((long long)pValue2 + 0x130);
            pArg3 = (void* )((long long)pArg3 + 0x130);
        }
        while (pArg3 != pValue1);
        nValue1 = pObject[1];
        nValue2 = *pObject;
    }
    sub_0000000140548120((Element_0000000140548120 *)pValue2, (Element_0000000140548120 *)((void* )(nValue1 * 0x130 + nValue2)));
    pObject[1] = ((long long)pValue2 - *pObject) / 0x130;
    return pArg2;
}
