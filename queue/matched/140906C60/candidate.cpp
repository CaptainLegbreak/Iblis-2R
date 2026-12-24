struct IAllocator_140906C60
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
extern void** g_0000000141C1DCD0;   // 0x0000000141C1DCD0

struct Owner_1407D2E40;

// The top bit of the capacity word marks storage the array does not own.
struct Array_1407D2E40
{
    Owner_1407D2E40* pData;                        // 0x00
    unsigned long long nCount;                  // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;

    ~Array_1407D2E40();   // 0x00000001407D2E40
};

struct Pair_140907240
{
    void* p00;                          // 0x00
    Array_1407D2E40 aMember;            // 0x08
};

struct Array_00000001409070C0
{
    Pair_140907240* pData;                   // 0x00
    unsigned long long nCount;                  // 0x08
    unsigned long long nCapacity;               // 0x10, top bit: the storage is not owned
};

void* sub_00000001409070C0(Array_00000001409070C0* pThis, unsigned long long nRequired);   // 0x00000001409070C0
Pair_140907240* sub_0000000140907240(const Pair_140907240* pFirst, const Pair_140907240* pLast, Pair_140907240* pDest);   // 0x0000000140907240

// Grows the array of 32-byte elements to hold at least nCount: moves them into new storage, destroys the old ones and
// frees the old storage when it was owned.
// 0x0000000140906C60
void sub_0000000140906C60(Array_00000001409070C0* pThis, unsigned long long nCount)
{
    if (nCount <= (pThis->nCapacity & 0x7FFFFFFFFFFFFFFF))
        return;
    void* pNew = sub_00000001409070C0(pThis, nCount);
    sub_0000000140907240((const Pair_140907240*)pThis->pData, (const Pair_140907240*)(pThis->pData + pThis->nCount), (Pair_140907240*)pNew);
    Pair_140907240* pEnd = pThis->pData + pThis->nCount;
    for (Pair_140907240* p = pThis->pData; p != pEnd; ++p)
        p->aMember.~Array_1407D2E40();
    if ((long long)pThis->nCapacity >= 0 && pThis->pData)
        reinterpret_cast<IAllocator_140906C60*>(&g_0000000141C1DCD0)->Free(pThis->pData);
    pThis->pData = static_cast<Pair_140907240*>(pNew);
    pThis->nCapacity = pThis->nCapacity & 0x7FFFFFFFFFFFFFFF;
}
