struct Target_140A34630
{
    void** pVtbl;
};

typedef void (*Fn_140A34630)(Target_140A34630* pTarget, int nValue, void* pData);

struct Source_140A34630
{
    char pad0[0x20];
    void* pData;   // 0x20
};

struct Owner_140A34630
{
    char pad0[0x30];
    Target_140A34630* pTarget;   // 0x30
    char pad38[0x40 - 0x38];
    void* pPending;              // 0x40
};

void sub_0000000140A38BA0(Owner_140A34630* pOwner);   // 0x0000000140A38BA0

// 0x0000000140A34630
void sub_0000000140A34630(Owner_140A34630* pOwner, int nValue, Source_140A34630* pSource)
{
    if (pOwner->pPending)
        sub_0000000140A38BA0(pOwner);
    Target_140A34630* pTarget = pOwner->pTarget;
    ((Fn_140A34630)pTarget->pVtbl[0x100 / 8])(pTarget, nValue, pSource->pData);
}
