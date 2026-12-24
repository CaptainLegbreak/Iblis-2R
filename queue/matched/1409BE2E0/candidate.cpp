struct sub_00000001409BE2E0_Target;
struct sub_00000001409BE2E0_Vtbl
{
    void* aSlots[52];
    void (*pfnSetOdd)(sub_00000001409BE2E0_Target* pThis, void* pData, int nCount, int nIndex);
    void (*pfnSetEven)(sub_00000001409BE2E0_Target* pThis, void* pData, int nCount, int nIndex);
};
struct sub_00000001409BE2E0_Target { sub_00000001409BE2E0_Vtbl* pVtbl; };
struct sub_00000001409BE2E0_Desc { int n0; unsigned char nKind; char pad[3]; int nCount; char pad2[4]; void* pData; };
struct sub_00000001409BE2E0_Owner { char pad[0x10]; sub_00000001409BE2E0_Target* pTarget; };

// 0x00000001409BE2E0
void sub_00000001409BE2E0(sub_00000001409BE2E0_Owner* pThis, sub_00000001409BE2E0_Desc* pDesc, int nIndex)
{
    sub_00000001409BE2E0_Target* pTarget = pThis->pTarget;
    if (pDesc->nKind == 1)
        pTarget->pVtbl->pfnSetEven(pTarget, pDesc->pData, pDesc->nCount, nIndex * 2);
    else
        pTarget->pVtbl->pfnSetOdd(pTarget, pDesc->pData, pDesc->nCount, nIndex * 2 + 1);
}
