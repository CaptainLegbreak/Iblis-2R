struct Resource_140A607A0
{
    void** pVtbl;
};

typedef void (*ReleaseFn_140A607A0)(Resource_140A607A0* pResource);

struct Owner_140A607A0
{
    char pad0[8];
    void* pFirst;    // 0x08
    void* pSecond;   // 0x10
};

// 0x0000000140A607A0
void sub_0000000140A607A0(Owner_140A607A0* pOwner, Resource_140A607A0* pFirst, Resource_140A607A0* pSecond)
{
    if (pFirst)
        ((ReleaseFn_140A607A0)pFirst->pVtbl[2])(pFirst);
    if (pSecond)
        ((ReleaseFn_140A607A0)pSecond->pVtbl[2])(pSecond);
    pOwner->pFirst = nullptr;
    pOwner->pSecond = nullptr;
}
