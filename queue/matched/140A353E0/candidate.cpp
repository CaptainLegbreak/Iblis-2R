struct D2Target140A353E0Strc;

struct D2TargetVtbl140A353E0Strc
{
    void* pVirtuals[0x258 / 8];
    void (*pfn258)(D2Target140A353E0Strc* pThis, void* pArg);   // 0x258
};

struct D2Target140A353E0Strc
{
    D2TargetVtbl140A353E0Strc* pVtbl;   // 0x00
};

struct D2Object140A353E0Strc
{
    char pad0x00[0x80];
    D2Target140A353E0Strc* pTarget;     // 0x80
};

struct D2Arg140A353E0Strc
{
    void* p0;                           // 0x00
    void* p8;                           // 0x08
};

// 0x0000000140A353E0
void sub_0000000140A353E0(D2Object140A353E0Strc* pObject, D2Arg140A353E0Strc* pArg)
{
    D2Target140A353E0Strc* pTarget = pObject->pTarget;
    pTarget->pVtbl->pfn258(pTarget, pArg->p8);
}
