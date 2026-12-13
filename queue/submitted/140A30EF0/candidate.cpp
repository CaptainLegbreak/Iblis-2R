struct sub_0000000140A30EF0_Target;
struct sub_0000000140A30EF0_Vtbl
{
    void* aSlots[52];
    void (*pfnSetOdd)(sub_0000000140A30EF0_Target* pThis, void* pData, int nCount, int nIndex);
    void (*pfnSetEven)(sub_0000000140A30EF0_Target* pThis, void* pData, int nCount, int nIndex);
};
struct sub_0000000140A30EF0_Target { sub_0000000140A30EF0_Vtbl* pVtbl; };
struct sub_0000000140A30EF0_Desc { int n0; unsigned char nKind; char pad[3]; int nCount; char pad2[4]; void* pData; };
struct sub_0000000140A30EF0_Owner { char pad[0x10]; sub_0000000140A30EF0_Target* pTarget; };

// 0x0000000140A30EF0
void sub_0000000140A30EF0(sub_0000000140A30EF0_Owner* pThis, sub_0000000140A30EF0_Desc* pDesc, int nIndex)
{
    sub_0000000140A30EF0_Target* pTarget = pThis->pTarget;
    if (pDesc->nKind == 1)
        pTarget->pVtbl->pfnSetEven(pTarget, pDesc->pData, pDesc->nCount, nIndex * 2);
    else
        pTarget->pVtbl->pfnSetOdd(pTarget, pDesc->pData, pDesc->nCount, nIndex * 2 + 1);
}
