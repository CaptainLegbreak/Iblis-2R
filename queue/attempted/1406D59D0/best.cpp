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

extern char g_0000000141A87F18[];   // 0x0000000141A87F18  (the allocator object)

struct Element_1406D59D0
{
    void* p00;                              // 0x00
    void* p08;                              // 0x08
};

struct Array_1406D59D0
{
    Element_1406D59D0* pData;                           // 0x00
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

inline void Assign_1406D59D0(Array_1406D59D0* pThis, const Element_1406D59D0* pFirst, const Element_1406D59D0* pLast)
{
    pThis->nSize = 0;
    unsigned long long nCount = pLast - pFirst;
    if (nCount > pThis->nCapacity || !pThis->bFixed)
    {
        pThis->pData = (Element_1406D59D0*)reinterpret_cast<IAllocator_415AEB00*>(g_0000000141A87F18)->Allocate(nCount * sizeof(Element_1406D59D0), 8);
        pThis->nCapacityWord = nCount & 0x7FFFFFFFFFFFFFFF;
    }
    Element_1406D59D0* pOut = pThis->pData;
    for (; pFirst != pLast; ++pFirst, ++pOut)
    {
        *pOut = *pFirst;
    }
    pThis->nSize = nCount;
}

// 0x00000001406D59D0
void sub_00000001406D59D0(Array_1406D59D0* pThis, Array_1406D59D0* pOther)
{
    if (!pOther->bFixed)
    {
        Element_1406D59D0* pData = pOther->pData;
        pThis->bFixed = 0;
        pThis->pData = pData;
        pThis->nSize = pOther->nSize;
        pThis->nCapacity = pOther->nCapacity;
        pOther->pData = 0;
        pOther->nSize = 0;
        pOther->nCapacity = 0;
        return;
    }
    const Element_1406D59D0* pFirst = pOther->pData;
    Assign_1406D59D0(pThis, pFirst, pFirst + pOther->nSize);
}
