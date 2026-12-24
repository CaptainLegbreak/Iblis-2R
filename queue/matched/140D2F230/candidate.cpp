struct sub_0000000140D2F230_Item;
struct sub_0000000140D2F230_Vtbl { void* aSlots[31]; int (*pfnUpdate)(sub_0000000140D2F230_Item* pThis); };
struct sub_0000000140D2F230_Item { sub_0000000140D2F230_Vtbl* pVtbl; };
struct sub_0000000140D2F230_Obj { char pad[0xC0]; int nCount; char pad2[4]; sub_0000000140D2F230_Item* apItems[1]; };

// 0x0000000140D2F230
int sub_0000000140D2F230(sub_0000000140D2F230_Obj* pThis)
{
    int nResult = 0;
    for (int i = 0; i < pThis->nCount; i++)
        nResult = pThis->apItems[i]->pVtbl->pfnUpdate(pThis->apItems[i]);
    return nResult;
}
