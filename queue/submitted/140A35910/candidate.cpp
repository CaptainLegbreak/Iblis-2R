struct sub_0000000140A35910_Target;
struct sub_0000000140A35910_Vtbl
{
    void* aSlots[52];
    void (*pfnSetOdd)(sub_0000000140A35910_Target* pThis, void* pData, int nCount, int nIndex);
    void (*pfnSetEven)(sub_0000000140A35910_Target* pThis, void* pData, int nCount, int nIndex);
};
struct sub_0000000140A35910_Target { sub_0000000140A35910_Vtbl* pVtbl; };
struct sub_0000000140A35910_Desc { int n0; unsigned char nKind; char pad[3]; int nCount; char pad2[4]; void* pData; };
struct sub_0000000140A35910_Owner { char pad[0x30]; sub_0000000140A35910_Target* pTarget; };

// 0x0000000140A35910
void sub_0000000140A35910(sub_0000000140A35910_Owner* pThis, sub_0000000140A35910_Desc* pDesc, int nIndex)
{
    sub_0000000140A35910_Target* pTarget = pThis->pTarget;
    if (pDesc->nKind == 1)
        pTarget->pVtbl->pfnSetEven(pTarget, pDesc->pData, pDesc->nCount, nIndex * 2);
    else
        pTarget->pVtbl->pfnSetOdd(pTarget, pDesc->pData, pDesc->nCount, nIndex * 2 + 1);
}
