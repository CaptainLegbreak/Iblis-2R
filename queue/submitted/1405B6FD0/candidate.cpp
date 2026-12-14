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
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct RefCount_1405B6FD0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    volatile long nUses;    // 0x08
    volatile long nWeaks;   // 0x0C
};

struct Array_1405B6FD0
{
    void* pData;                        // 0x00
    long long nCount;                   // 0x08
    long long nCapacity;                // 0x10, negative when the storage is not owned

    ~Array_1405B6FD0()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
    }
};

struct WeakRef_1405B6FD0
{
    void* pObject;                      // 0x00
    RefCount_1405B6FD0* pRep;           // 0x08

    ~WeakRef_1405B6FD0()
    {
        RefCount_1405B6FD0* p = pRep;
        if (p && _InterlockedExchangeAdd(&p->nWeaks, -1) == 1)
            p->DeleteThis();
    }
};

struct Element_1405B6FD0
{
    void* p00;                          // 0x00
    Array_1405B6FD0 tArray;             // 0x08
    char aUnk20[0x40];                  // 0x20
    WeakRef_1405B6FD0 tWeak;            // 0x60
};

// Destroys the elements in [pFirst, pLast).
// 0x00000001405B6FD0
void sub_00000001405B6FD0(Element_1405B6FD0* pFirst, Element_1405B6FD0* pLast)
{
    for (; pFirst != pLast; ++pFirst)
        pFirst->~Element_1405B6FD0();
}
