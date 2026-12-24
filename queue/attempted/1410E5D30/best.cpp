struct Target_1410E5D30
{
    void** pVtbl;   // 0x00
};

struct Vtbl_1410E5D30
{
    char pad78[0x78];
    void (*pfn78)(Target_1410E5D30*, void*);
};

struct Inner_1410E5D30
{
    char pad08[0x08];
    Target_1410E5D30* pTarget;   // 0x08
    char pad10[0x08];
    void* pArg;                  // 0x18
};

struct Obj_1410E5D30
{
    char pad80[0x80];
    Inner_1410E5D30* pInner;     // 0x80
};

// 0x00000001410E5D30
void sub_00000001410E5D30(Obj_1410E5D30* pThis)
{
    Inner_1410E5D30* pInner = pThis->pInner;
    (*(Vtbl_1410E5D30**)pInner->pTarget)->pfn78(pInner->pTarget, pInner->pArg);
}
