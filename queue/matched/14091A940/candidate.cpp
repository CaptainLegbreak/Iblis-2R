extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
struct Allocator_14091A940
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, int nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
extern void** g_0000000141D0CEA0;   // 0x0000000141D0CEA0

struct Array_000000014091ACE0
{
    void* pData;                                // 0x00
    unsigned long long nCount;                  // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bFlag : 1;
};
void* sub_000000014091ACE0(Array_000000014091ACE0* pThis, unsigned long long nRequired);   // 0x000000014091ACE0

inline void Copy_14091A940(void** pFrom, void** pEnd, void** pTo)
{
    for (; pFrom != pEnd; ++pFrom, ++pTo)
        *pTo = *pFrom;
}

// push_back for an array of 8-byte elements: grows by half when full (copying the elements over and freeing the old
// block unless it is borrowed), taking the value from the new block when it pointed into the old one.
// 0x000000014091A940
void sub_000000014091A940(Array_000000014091ACE0* pThis, void* const* pValue)
{
    void** pData = (void**)pThis->pData;
    unsigned long long nIndex = pValue - pData;
    if (pThis->nCount == pThis->nCapacity && pThis->nCapacity + 1 > pThis->nCapacity)
    {
        void** pNew = (void**)sub_000000014091ACE0(pThis, pThis->nCapacity + 1);
        Copy_14091A940((void**)pThis->pData, (void**)pThis->pData + pThis->nCount, pNew);
        void* pOld = pThis->pData;
        if (!pThis->bFlag && pOld)
            reinterpret_cast<Allocator_14091A940*>(&g_0000000141D0CEA0)->Free(pOld);
        pThis->pData = pNew;
        pThis->bFlag = 0;
        pData = pNew;
    }
    void** pDest = &pData[pThis->nCount];
    if (nIndex < pThis->nCount)
        pValue = &pData[nIndex];
    *pDest = *pValue;
    // non-original: compiler barrier, keeps the original order of the statements around it
    _ReadWriteBarrier();
    ++pThis->nCount;
}
