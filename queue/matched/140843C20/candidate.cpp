#include <intrin.h>

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

// A buffer freed through the engine allocator unless the capacity is negative (borrowed storage).
struct Buffer_140843C20
{
    void* pData;               // 0x00
    long long nSize;           // 0x08
    long long nCapacity;       // 0x10

    ~Buffer_140843C20()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
    }
};


// A shared control block: strong and weak counts; slot 2 destroys the object, slot 3 frees the block.
struct RefCount_140843C20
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
struct Weak_140843C20
{
    void* pObject;          // 0x00
    RefCount_140843C20* pRefCount;  // 0x08

    ~Weak_140843C20()
    {
        if (pRefCount)
        {
            pRefCount->ReleaseWeak();
        }
    }
};

// A shared pointer: the object and its control block.
struct Shared_140843C20
{
    void* pObject;          // 0x00
    RefCount_140843C20* pRefCount;  // 0x08

    ~Shared_140843C20()
    {
        if (pRefCount)
        {
            pRefCount->Release();
        }
    }
};

// One element.
struct Element_140843C20
{
    Shared_140843C20 tShared00;   // 0x0
    Buffer_140843C20 tBuffer10;   // 0x10
    char aPad28[0xA8];
};

// Destroys every element in [pFirst, pLast).
// 0x0000000140843C20
void sub_0000000140843C20(Element_140843C20* pFirst, Element_140843C20* pLast)
{
    for (; pFirst != pLast; ++pFirst)
    {
        pFirst->~Element_140843C20();
    }
}
