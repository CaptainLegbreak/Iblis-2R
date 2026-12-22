extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

struct IAllocator
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct DefaultAllocator
{
    const void* pVtbl;
};
extern const char g_0000000141788AB8[];   // 0x0000000141788AB8
extern DefaultAllocator g_0000000141F2E6B8;   // 0x0000000141F2E6B8
extern IAllocator* g_0000000141F2E780;   // 0x0000000141F2E780

// The inlined operator delete: installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    if (!g_0000000141F2E780)
    {
        g_0000000141F2E6B8.pVtbl = g_0000000141788AB8;
        g_0000000141F2E780 = reinterpret_cast<IAllocator*>(&g_0000000141F2E6B8);
    }
    return g_0000000141F2E780;
}

struct IAllocator_415AEB00 { virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3(); virtual void Free(void*); };
IAllocator_415AEB00* sub_0000000140BB4BD0(); // 0x0000000140BB4BD0

struct Adapter_140B2F0D0;
Adapter_140B2F0D0* sub_0000000140B2F0D0();   // 0x0000000140B2F0D0
extern const char g_0000000141776B08[];   // 0x0000000141776B08

// A counted object released through slot 1 of its vtable.
struct Counted_140B24CF0
{
    virtual void Slot0();
    virtual void Release();
    volatile long nRefs;                    // 0x08
};

struct Impl_140B24CF0
{
    void* p00;                              // 0x00
    Counted_140B24CF0* pCounted;            // 0x08
    char pad10[8];
    IAllocator* pAllocator;                 // 0x18
    void* pData;                            // 0x20
    char pad28[8];
    unsigned long long nTaggedAllocator;    // 0x30  bit 0 set: no allocator, nothing to free
    void* pTaggedData;                      // 0x38

    ~Impl_140B24CF0()
    {
        if (!(nTaggedAllocator & 1))
            ((IAllocator*)(nTaggedAllocator & ~1ull))->Free(pTaggedData);
        pAllocator->Free(pData);
        if (pCounted && _InterlockedExchangeAdd(&pCounted->nRefs, -1) == 1)
            pCounted->Release();
    }
};

struct String_140B24CF0
{
    char* pData;
    unsigned long long nSize;
    long long nCapacity;                    // negative: the text is in aBuffer
    char aBuffer[16];

    ~String_140B24CF0()
    {
        if (nCapacity >= 0)
        {
            char* p = pData;
            sub_0000000140BB4BD0()->Free(p);
        }
    }
};

struct Object_140B24CF0
{
    const void* pVtbl;                      // 0x00
    Impl_140B24CF0* pImpl;                  // 0x08
    String_140B24CF0 sFirst;                // 0x10
    char pad38[0x90 - 0x38];
    String_140B24CF0 sSecond;               // 0x90
};

// Scalar deleting destructor (compiler-made in the original): destroys and frees the implementation through the
// shared allocator adapter, frees both strings, then frees the object through the default allocator when bit 0 of
// the flags is set.
// 0x0000000140B24CF0
Object_140B24CF0* sub_0000000140B24CF0(Object_140B24CF0* pObject, unsigned int nFlags)
{
    pObject->pVtbl = g_0000000141776B08;
    if (Impl_140B24CF0* pImpl = pObject->pImpl)
    {
        IAllocator* pAdapter = (IAllocator*)sub_0000000140B2F0D0();
        pImpl->~Impl_140B24CF0();
        pAdapter->Free(pImpl);
    }
    pObject->sSecond.~String_140B24CF0();
    pObject->sFirst.~String_140B24CF0();
    if (nFlags & 1)
        GetAllocator()->Free(pObject);
    return pObject;
}
