// Switches between two views by mode: the inactive one is told to stop (two calls with 0), the active one becomes current.
struct sub_0000000140CD5210_View;
struct sub_0000000140CD5210_Vtbl
{
    void* aSlots[9];
    void (*pfnSetVisible)(sub_0000000140CD5210_View* pThis, int bValue);   // 0x48
    void (*pfnSetActive)(sub_0000000140CD5210_View* pThis, int bValue);    // 0x50
};
struct sub_0000000140CD5210_View { sub_0000000140CD5210_Vtbl* pVtbl; };

struct sub_0000000140CD5210_Obj
{
    char pad0x000[0x1D0];
    sub_0000000140CD5210_View** ppCurrent;      // 0x1D0
    char pad0x1D8[0x30];
    int nMode;                                  // 0x208
    char pad0x20C[0x14];
    sub_0000000140CD5210_View* pFirst;          // 0x220
    sub_0000000140CD5210_View* pSecond;         // 0x228
};

// 0x0000000140CD5210
void sub_0000000140CD5210(sub_0000000140CD5210_Obj* pThis, int nMode)
{
    pThis->nMode = nMode;
    sub_0000000140CD5210_View* pActive = nMode == 0 ? pThis->pFirst : pThis->pSecond;
    sub_0000000140CD5210_View* pInactive = nMode == 0 ? pThis->pSecond : pThis->pFirst;
    if (pInactive)
    {
        pInactive->pVtbl->pfnSetVisible(pInactive, 0);
        pInactive->pVtbl->pfnSetActive(pInactive, 0);
    }
    if (pActive)
        *pThis->ppCurrent = pActive;
}
