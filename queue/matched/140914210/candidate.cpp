#include <intrin.h>

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

// A buffer freed through the engine allocator unless the capacity is negative (borrowed storage).
struct Buffer_140914210
{
    void* pData;               // 0x00
    long long nSize;           // 0x08
    long long nCapacity;       // 0x10

    ~Buffer_140914210()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
    }
};


// A shared control block: strong and weak counts; slot 2 destroys the object, slot 3 frees the block.
struct RefCount_140914210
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
struct Weak_140914210
{
    void* pObject;          // 0x00
    RefCount_140914210* pRefCount;  // 0x08

    ~Weak_140914210()
    {
        if (pRefCount)
        {
            pRefCount->ReleaseWeak();
        }
    }
};

// A shared pointer: the object and its control block.
struct Shared_140914210
{
    void* pObject;          // 0x00
    RefCount_140914210* pRefCount;  // 0x08

    ~Shared_140914210()
    {
        if (pRefCount)
        {
            pRefCount->Release();
        }
    }
};

// One element.
struct Element_140914210
{
    char aPad00[0x08];
    Shared_140914210 tShared08;   // 0x08
    char aPad18[0x08];
    Buffer_140914210 tBuffer20;   // 0x20
    char aPad38[0x40];
};

// Destroys every element in [pFirst, pLast).
// 0x0000000140914210
void sub_0000000140914210(Element_140914210* pFirst, Element_140914210* pLast)
{
    for (; pFirst != pLast; ++pFirst)
    {
        pFirst->~Element_140914210();
    }
}
