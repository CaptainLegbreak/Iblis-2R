// Takes over another array of owned pointers: its storage when it has its own, otherwise the pointers one by one, leaving
// the other array's cleared.
struct IAllocator_415AEB00;
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
struct AllocatorVtbl_14057EA60
{
    void* pfnSlot0;
    void* (*pfnAllocate)(IAllocator_415AEB00*, unsigned long long, unsigned long long);
};

struct Array_14057EA60
{
    void** pData;                               // 0x00
    unsigned long long nSize;                   // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;
};

// 0x000000014057EA60
void sub_000000014057EA60(Array_14057EA60* pThis, Array_14057EA60* pOther)
{
    if (!pOther->bNotOwned)
    {
        pThis->pData = pOther->pData;
        pThis->bNotOwned = 0;
        pThis->nSize = pOther->nSize;
        pThis->nCapacity = pOther->nCapacity;
        pOther->pData = nullptr;
        pOther->nSize = 0;
        pOther->nCapacity = 0;
        return;
    }
    pThis->nSize = 0;
    struct { void** v; } pFrom;   // non-original: a one-member struct decides the register
    pFrom.v = pOther->pData;
    struct { void** v; } pEnd;
    pEnd.v = pFrom.v + pOther->nSize;
    const long long nCount = pEnd.v - pFrom.v;
    if ((unsigned long long)nCount > pThis->nCapacity || !pThis->bNotOwned)
    {
        IAllocator_415AEB00* pAllocator = sub_0000000140BB4BD0();
        void* (*pfnAllocate)(IAllocator_415AEB00*, unsigned long long, unsigned long long) = (*reinterpret_cast<AllocatorVtbl_14057EA60**>(pAllocator))->pfnAllocate;
        pThis->pData = static_cast<void**>(pfnAllocate(pAllocator, nCount * sizeof(void*), 16));
        pThis->nCapacity = nCount;
        pThis->bNotOwned = 0;
    }
    void** pTo = pThis->pData;
    for (; pFrom.v != pEnd.v; ++pFrom.v, ++pTo)
    {
        void* p = *pFrom.v;
        *pTo = p;
        *pFrom.v = nullptr;
    }
    pThis->nSize = nCount;
}
