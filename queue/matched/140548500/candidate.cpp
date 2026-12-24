extern "C" long _InterlockedExchangeAdd(long volatile* Addend, long Value);
#pragma intrinsic(_InterlockedExchangeAdd)

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct RefCount_140548500
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    volatile long nUses;    // 0x08
    volatile long nWeaks;   // 0x0C
};

struct Array_140548500
{
    void* pData;                        // 0x00
    long long nCount;                   // 0x08
    long long nCapacity;                // 0x10, negative when the storage is not owned

    ~Array_140548500()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
    }
};

struct WeakRef_140548500
{
    void* pObject;                      // 0x00
    RefCount_140548500* pRep;           // 0x08

    ~WeakRef_140548500()
    {
        RefCount_140548500* p = pRep;
        if (p && _InterlockedExchangeAdd(&p->nWeaks, -1) == 1)
            p->DeleteThis();
    }
};

struct Element_140548500
{
    void* p00;                          // 0x00
    Array_140548500 tArray;             // 0x08
    char aUnk20[0x40];                  // 0x20
    WeakRef_140548500 tWeak;            // 0x60
};

// Destroys the elements in [pFirst, pLast).
// 0x0000000140548500
void sub_0000000140548500(Element_140548500* pFirst, Element_140548500* pLast)
{
    for (; pFirst != pLast; ++pFirst)
        pFirst->~Element_140548500();
}
