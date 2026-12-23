struct IAllocator_140979630
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
extern void** g_0000000141D0CEA0;   // 0x0000000141D0CEA0

struct Owner_140843FB0;

// The top bit of the capacity word marks storage the array does not own.
struct Array_140843FB0
{
    Owner_140843FB0* pData;                        // 0x00
    unsigned long long nCount;                  // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;

    ~Array_140843FB0();   // 0x0000000140843FB0
};

struct Pair_140979C80
{
    void* p00;                          // 0x00
    Array_140843FB0 aMember;            // 0x08
};

struct Array_0000000140979A90
{
    Pair_140979C80* pData;                   // 0x00
    unsigned long long nCount;                  // 0x08
    unsigned long long nCapacity;               // 0x10, top bit: the storage is not owned
};

void* sub_0000000140979A90(Array_0000000140979A90* pThis, unsigned long long nRequired);   // 0x0000000140979A90
Pair_140979C80* sub_0000000140979C80(const Pair_140979C80* pFirst, const Pair_140979C80* pLast, Pair_140979C80* pDest);   // 0x0000000140979C80

// Grows the array of 32-byte elements to hold at least nCount: moves them into new storage, destroys the old ones and
// frees the old storage when it was owned.
// 0x0000000140979630
void sub_0000000140979630(Array_0000000140979A90* pThis, unsigned long long nCount)
{
    if (nCount <= (pThis->nCapacity & 0x7FFFFFFFFFFFFFFF))
        return;
    void* pNew = sub_0000000140979A90(pThis, nCount);
    sub_0000000140979C80((const Pair_140979C80*)pThis->pData, (const Pair_140979C80*)(pThis->pData + pThis->nCount), (Pair_140979C80*)pNew);
    Pair_140979C80* pEnd = pThis->pData + pThis->nCount;
    for (Pair_140979C80* p = pThis->pData; p != pEnd; ++p)
        p->aMember.~Array_140843FB0();
    if ((long long)pThis->nCapacity >= 0 && pThis->pData)
        reinterpret_cast<IAllocator_140979630*>(&g_0000000141D0CEA0)->Free(pThis->pData);
    pThis->pData = static_cast<Pair_140979C80*>(pNew);
    pThis->nCapacity = pThis->nCapacity & 0x7FFFFFFFFFFFFFFF;
}
