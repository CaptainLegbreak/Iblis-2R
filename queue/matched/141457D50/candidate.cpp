struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

// A shared control block: strong and weak counts; slot 2 destroys the object, slot 3 frees the block.
struct RefCount_141457D50
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();

    long nUses;    // 0x08
    long nWeaks;   // 0x0C

    // Drops a weak reference: the last one frees the block.
    void ReleaseWeak()
    {
        if (_InterlockedExchangeAdd(&nWeaks, -1) == 1)
        {
            DeleteThis();
        }
    }

    // Drops a strong reference: the last one destroys the object, then drops the weak reference it held.
    void Release()
    {
        if (_InterlockedExchangeAdd(&nUses, -1) == 1)
        {
            Destroy();
            if (_InterlockedExchangeAdd(&nWeaks, -1) == 1)
            {
                DeleteThis();
            }
        }
    }
};

// A weak pointer: the object and its control block.
struct Weak_141457D50
{
    void* pObject;          // 0x00
    RefCount_141457D50* pRefCount;  // 0x08

    ~Weak_141457D50()
    {
        if (pRefCount)
        {
            pRefCount->ReleaseWeak();
        }
    }
};

// A shared pointer: the object and its control block.
struct Shared_141457D50
{
    void* pObject;          // 0x00
    RefCount_141457D50* pRefCount;  // 0x08

    ~Shared_141457D50()
    {
        if (pRefCount)
        {
            pRefCount->Release();
        }
    }
};

// One element.
struct Element_141457D50
{
    Shared_141457D50 tShared00;   // 0x0
    Weak_141457D50 tWeak10;   // 0x10
};

// Destroys every element in [pFirst, pLast).
// 0x0000000141457D50
void sub_0000000141457D50(Element_141457D50* pFirst, Element_141457D50* pLast)
{
    for (; pFirst != pLast; ++pFirst)
    {
        pFirst->~Element_141457D50();
    }
}
