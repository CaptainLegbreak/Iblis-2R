struct sub_0000000140DB35E0_Item;
struct sub_0000000140DB35E0_Vtbl { void* aSlots[32]; int (*pfnUpdate)(sub_0000000140DB35E0_Item* pThis); };
struct sub_0000000140DB35E0_Item { sub_0000000140DB35E0_Vtbl* pVtbl; };
struct sub_0000000140DB35E0_Obj { char pad[0xC0]; int nCount; char pad2[4]; sub_0000000140DB35E0_Item* apItems[1]; };

// 0x0000000140DB35E0
int sub_0000000140DB35E0(sub_0000000140DB35E0_Obj* pThis)
{
    int nResult = 0;
    for (int i = 0; i < pThis->nCount; i++)
        nResult = pThis->apItems[i]->pVtbl->pfnUpdate(pThis->apItems[i]);
    return nResult;
}
