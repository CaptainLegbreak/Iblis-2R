struct sub_0000000140DB3560_Item;
struct sub_0000000140DB3560_Vtbl { void* aSlots[30]; int (*pfnForward)(sub_0000000140DB3560_Item* pThis, float fValue); };
struct sub_0000000140DB3560_Item { sub_0000000140DB3560_Vtbl* pVtbl; };
struct sub_0000000140DB3560_Obj { char pad[0xC0]; int nCount; char pad2[4]; sub_0000000140DB3560_Item* apItems[1]; };

// 0x0000000140DB3560
int sub_0000000140DB3560(sub_0000000140DB3560_Obj* pThis, float fValue)
{
    int nResult = 0;
    for (int i = 0; i < pThis->nCount; i++)
        nResult = pThis->apItems[i]->pVtbl->pfnForward(pThis->apItems[i], fValue);
    return nResult;
}
