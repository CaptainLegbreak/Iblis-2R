struct sub_00000001409C2C20_Target;
struct sub_00000001409C2C20_Vtbl
{
    void* aSlots[52];
    void (*pfnSetOdd)(sub_00000001409C2C20_Target* pThis, void* pData, int nCount, int nIndex);
    void (*pfnSetEven)(sub_00000001409C2C20_Target* pThis, void* pData, int nCount, int nIndex);
};
struct sub_00000001409C2C20_Target { sub_00000001409C2C20_Vtbl* pVtbl; };
struct sub_00000001409C2C20_Desc { int n0; unsigned char nKind; char pad[3]; int nCount; char pad2[4]; void* pData; };
struct sub_00000001409C2C20_Owner { char pad[0x30]; sub_00000001409C2C20_Target* pTarget; };

// 0x00000001409C2C20
void sub_00000001409C2C20(sub_00000001409C2C20_Owner* pThis, sub_00000001409C2C20_Desc* pDesc, int nIndex)
{
    sub_00000001409C2C20_Target* pTarget = pThis->pTarget;
    if (pDesc->nKind == 1)
        pTarget->pVtbl->pfnSetEven(pTarget, pDesc->pData, pDesc->nCount, nIndex * 2);
    else
        pTarget->pVtbl->pfnSetOdd(pTarget, pDesc->pData, pDesc->nCount, nIndex * 2 + 1);
}
