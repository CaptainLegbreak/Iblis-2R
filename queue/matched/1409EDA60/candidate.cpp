struct Resource_1409EDA60
{
    void** pVtbl;
};

typedef void (*ReleaseFn_1409EDA60)(Resource_1409EDA60* pResource);

struct Owner_1409EDA60
{
    char pad0[8];
    void* pFirst;    // 0x08
    void* pSecond;   // 0x10
};

// 0x00000001409EDA60
void sub_00000001409EDA60(Owner_1409EDA60* pOwner, Resource_1409EDA60* pFirst, Resource_1409EDA60* pSecond)
{
    if (pFirst)
        ((ReleaseFn_1409EDA60)pFirst->pVtbl[2])(pFirst);
    if (pSecond)
        ((ReleaseFn_1409EDA60)pSecond->pVtbl[2])(pSecond);
    pOwner->pFirst = nullptr;
    pOwner->pSecond = nullptr;
}
