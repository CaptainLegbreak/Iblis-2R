// Moves a blz::vector of 64-byte elements into this one (this is newly built over its inline buffer): an owned heap
// buffer is taken over whole; elements in a not-owned buffer are moved one by one into this vector's buffer, which
// is allocated first when it is too small or not its inline one.
struct IAllocator_415AEB00;

struct IAllocatorVtbl_140534BD0
{
    void* pfn00;
    void* (*pfnAllocate)(IAllocator_415AEB00* pThis, unsigned long long nSize, unsigned long long nAlignment);
};

struct IAllocator_415AEB00
{
    IAllocatorVtbl_140534BD0* pVtbl;
};

IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Payload_140534BD0
{
    unsigned long long a[5];
};

struct Element_140534BD0
{
    void* p00;                              // 0x00
    void* pOwned;                           // 0x08
    int n10;                                // 0x10
    unsigned char b14;                      // 0x14
    unsigned char b15;                      // 0x15
    Payload_140534BD0 tPayload;             // 0x18
};

struct Vector_140534BD0
{
    Element_140534BD0* pData;               // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10, top bit set while the buffer is not owned

    void MoveFrom(Vector_140534BD0& o);
};

// 0x0000000140534BD0
void Vector_140534BD0::MoveFrom(Vector_140534BD0& o)
{
    if (o.nCapacity >= 0)
    {
        nCapacity &= 0x7FFFFFFFFFFFFFFF;
        pData = o.pData;
        nSize = o.nSize;
        nCapacity = o.nCapacity & 0x7FFFFFFFFFFFFFFF;
        o.nCapacity &= 0x8000000000000000;
        o.pData = nullptr;
        o.nSize = 0;
        return;
    }
    nSize = 0;
    Element_140534BD0* pSrc = o.pData;
    Element_140534BD0* pEnd = pSrc + o.nSize;
    const long long nCount = pEnd - pSrc;
    if ((unsigned long long)nCount > (unsigned long long)(nCapacity & 0x7FFFFFFFFFFFFFFF) || nCapacity >= 0)
    {
        IAllocator_415AEB00* pAllocator = sub_0000000140B3AC60();
        auto pfnAllocate = pAllocator->pVtbl->pfnAllocate;
        pData = static_cast<Element_140534BD0*>(pfnAllocate(pAllocator, nCount * sizeof(Element_140534BD0), 16));
        nCapacity = nCount & 0x7FFFFFFFFFFFFFFF;
    }
    Element_140534BD0* pDst = pData;
    for (; pSrc != pEnd; ++pSrc, ++pDst)
    {
        pDst->p00 = pSrc->p00;
        pDst->pOwned = pSrc->pOwned;
        pSrc->pOwned = nullptr;
        pDst->n10 = pSrc->n10;
        pDst->b14 = pSrc->b14;
        pDst->b15 = pSrc->b15;
        pDst->tPayload = pSrc->tPayload;
    }
    nSize = nCount;
}
