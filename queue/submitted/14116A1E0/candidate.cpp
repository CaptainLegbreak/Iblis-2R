struct Target_14116A1E0
{
    void** pVtbl;   // 0x00
};

struct Vtbl_14116A1E0
{
    char pad78[0x78];
    void (*pfn78)(Target_14116A1E0*, void*);
};

struct Inner_14116A1E0
{
    char pad08[0x08];
    Target_14116A1E0* pTarget;   // 0x08
    char pad10[0x08];
    void* pArg;                  // 0x18
};

struct Obj_14116A1E0
{
    char pad80[0x80];
    Inner_14116A1E0* pInner;     // 0x80
};

// 0x000000014116A1E0
void sub_000000014116A1E0(Obj_14116A1E0* pThis)
{
    Inner_14116A1E0* pInner = pThis->pInner;
    (*(Vtbl_14116A1E0**)pInner->pTarget)->pfn78(pInner->pTarget, pInner->pArg);
}
