struct sub_0000000140DB3500_Item;
struct sub_0000000140DB3500_Vtbl { void* aSlots[31]; int (*pfnUpdate)(sub_0000000140DB3500_Item* pThis); };
struct sub_0000000140DB3500_Item { sub_0000000140DB3500_Vtbl* pVtbl; };
struct sub_0000000140DB3500_Obj { char pad[0xC0]; int nCount; char pad2[4]; sub_0000000140DB3500_Item* apItems[1]; };

// 0x0000000140DB3500
int sub_0000000140DB3500(sub_0000000140DB3500_Obj* pThis)
{
    int nResult = 0;
    for (int i = 0; i < pThis->nCount; i++)
        nResult = pThis->apItems[i]->pVtbl->pfnUpdate(pThis->apItems[i]);
    return nResult;
}
