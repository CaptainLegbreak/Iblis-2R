// iblis: std:c++17
struct Element_00000001404D98D0;
struct Item_140528E70;
Item_140528E70* sub_0000000140528E70(Item_140528E70* pThis, Item_140528E70* pOther);   // 0x0000000140528E70
void sub_00000001404D98D0(Element_00000001404D98D0 *, Element_00000001404D98D0 *);   // 0x00000001404D98D0

// Lifted from the image's own code with Ghidra's decompiler, its shape then found by search: names and types are inferred.
// 0x000000014050C990
void* sub_000000014050C990(long long *pObject, void* pArg2, void* pArg3)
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
            sub_0000000140528E70((Item_140528E70*)pValue2, (Item_140528E70*)pArg3);
            pValue2 = (void* )((long long)pValue2 + 0x130);
            pArg3 = (void* )((long long)pArg3 + 0x130);
        }
        while (pArg3 != pValue1);
        nValue1 = pObject[1];
        nValue2 = *pObject;
    }
    sub_00000001404D98D0((Element_00000001404D98D0 *)pValue2, (Element_00000001404D98D0 *)((void* )(nValue1 * 0x130 + nValue2)));
    pObject[1] = ((long long)pValue2 - *pObject) / 0x130;
    return pArg2;
}
