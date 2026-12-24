struct sub_0000000140D2F310_Item;
struct sub_0000000140D2F310_Vtbl { void* aSlots[32]; int (*pfnUpdate)(sub_0000000140D2F310_Item* pThis); };
struct sub_0000000140D2F310_Item { sub_0000000140D2F310_Vtbl* pVtbl; };
struct sub_0000000140D2F310_Obj { char pad[0xC0]; int nCount; char pad2[4]; sub_0000000140D2F310_Item* apItems[1]; };

// 0x0000000140D2F310
int sub_0000000140D2F310(sub_0000000140D2F310_Obj* pThis)
{
    int nResult = 0;
    for (int i = 0; i < pThis->nCount; i++)
        nResult = pThis->apItems[i]->pVtbl->pfnUpdate(pThis->apItems[i]);
    return nResult;
}
