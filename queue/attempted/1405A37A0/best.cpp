// Moves an array of 0x138-byte elements into this one, whose storage is set up already. Heap storage the source owns
// is taken over; otherwise the elements are move-constructed into our storage (a new block when ours is too small or
// not the fixed buffer).
#include <new>

struct IAllocator_415AEB00;
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
struct IAlloc_1405A37A0;
struct IAllocVtbl_1405A37A0
{
    void (*pReserved0)();
    void* (*pfnAlloc)(IAlloc_1405A37A0* pAllocator, unsigned long long nSize, unsigned long long nAlign);   // +0x08
};
struct IAlloc_1405A37A0
{
    const IAllocVtbl_1405A37A0* pVtbl;
};

struct Record_1405C0CF0
{
    char a[0x138];

    Record_1405C0CF0(Record_1405C0CF0&& tOther);   // 0x00000001405C0CF0
};

struct Array_1405A37A0
{
    Record_1405C0CF0* pData;                // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bFixed : 1;          //      set: pData is storage the array does not own
};

inline void Assign_1405A37A0(Array_1405A37A0* pThis, Record_1405C0CF0* pFirst, Record_1405C0CF0* pLast)
{
    unsigned long long nCount = pLast - pFirst;
    pThis->nSize = 0;
    if (nCount > pThis->nCapacity || !pThis->bFixed)
    {
        IAlloc_1405A37A0* pAllocator = reinterpret_cast<IAlloc_1405A37A0*>(sub_0000000140BB4BD0());
        void* (*pfnAlloc)(IAlloc_1405A37A0*, unsigned long long, unsigned long long) = pAllocator->pVtbl->pfnAlloc;
        pThis->pData = (Record_1405C0CF0*)pfnAlloc(pAllocator, nCount * sizeof(Record_1405C0CF0), 16);
        *(unsigned long long*)((char*)pThis + 0x10) = nCount & 0x7FFFFFFFFFFFFFFF;
    }
    Record_1405C0CF0* pOut = pThis->pData;
    for (Record_1405C0CF0* p = pFirst; p != pLast; ++p, ++pOut)
        new (pOut) Record_1405C0CF0(static_cast<Record_1405C0CF0&&>(*p));
    pThis->nSize = nCount;
}

// 0x00000001405A37A0
void sub_00000001405A37A0(Array_1405A37A0* pThis, Array_1405A37A0* pOther)
{
    if (!pOther->bFixed)
    {
        pThis->bFixed = 0;
        pThis->pData = pOther->pData;
        pThis->nSize = pOther->nSize;
        pThis->nCapacity = pOther->nCapacity;
        pOther->pData = nullptr;
        pOther->nSize = 0;
        pOther->nCapacity = 0;
        return;
    }
    Assign_1405A37A0(pThis, pOther->pData, pOther->pData + pOther->nSize);
}
