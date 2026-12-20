// iblis: std:c++17
// Moves an array of 16-byte elements into this one (whose storage is set up already). Heap storage the source owns
// is taken over; otherwise the elements are copied into our storage (a new block when ours is too small or not the
// fixed buffer).
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};

IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Element_14008ACC0
{
    void* p00;                              // 0x00
    void* p08;                              // 0x08
};

struct Array_14008ACC0
{
    Element_14008ACC0* pData;                           // 0x00
    unsigned long long nSize;               // 0x08
    union
    {
        struct
        {
            unsigned long long nCapacity : 63;  // 0x10
            unsigned long long bFixed : 1;      //      set: pData is storage the array does not own
        };
        unsigned long long nCapacityWord;       // 0x10
    };
};

// 0x000000014008ACC0
void sub_000000014008ACC0(Array_14008ACC0* pThis, Array_14008ACC0* pOther)
{
    if (!pOther->bFixed)
    {
        Element_14008ACC0* ppData = pOther->pData;
        pThis->bFixed = 0;
        pThis->pData = ppData;
        pThis->nSize = pOther->nSize;
        pThis->nCapacity = pOther->nCapacity;
        pOther->pData = 0;
        pOther->nSize = 0;
        pOther->nCapacity = 0;
        return;
    }
    pThis->nSize = 0;
    Element_14008ACC0* ppBegin = pOther->pData;
    Element_14008ACC0* ppEnd = ppBegin + pOther->nSize;
    unsigned long long nCount = ppEnd - ppBegin;
    if (nCount > pThis->nCapacity || !pThis->bFixed)
    {
        pThis->pData = (Element_14008ACC0*)sub_0000000140BB4BD0()->Allocate(nCount * sizeof(Element_14008ACC0), 16);
        pThis->nCapacityWord = nCount & 0x7FFFFFFFFFFFFFFF;
    }
    Element_14008ACC0* ppOut = pThis->pData;
    for (; ppBegin != ppEnd; ++ppBegin, ++ppOut)
    {
        *ppOut = *ppBegin;
    }
    pThis->nSize = nCount;
}
