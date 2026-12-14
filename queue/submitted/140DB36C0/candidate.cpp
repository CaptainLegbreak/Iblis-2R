struct sub_0000000140DB36C0_Item;
struct sub_0000000140DB36C0_Vtbl { void* aSlots[34]; int (*pfnForward)(sub_0000000140DB36C0_Item* pThis, void* pArg); };
struct sub_0000000140DB36C0_Item { sub_0000000140DB36C0_Vtbl* pVtbl; };
struct sub_0000000140DB36C0_Obj { char pad[0xC0]; int nCount; char pad2[4]; sub_0000000140DB36C0_Item* apItems[1]; };

// 0x0000000140DB36C0
int sub_0000000140DB36C0(sub_0000000140DB36C0_Obj* pThis, void* pArg)
{
    int nResult = 0;
    for (int i = 0; i < pThis->nCount; i++)
        nResult = pThis->apItems[i]->pVtbl->pfnForward(pThis->apItems[i], pArg);
    return nResult;
}
