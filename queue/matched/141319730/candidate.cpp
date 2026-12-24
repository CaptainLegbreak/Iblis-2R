// Destructor body: frees the second owned buffer, tears down the small-buffer callback, then frees the first owned
// buffer; each buffer goes back to the default allocator only when its capacity is not negative.
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60(); // 0x0000000140B3AC60

struct Callable_141319730
{
    virtual void Destroy(bool bFree) = 0;
};

union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005EF70(Tagged14005F1C0* pTagged); // 0x000000014005EF70

struct Buffer_141319730
{
    void* pData;         // 0x00
    long long nSize;     // 0x08
    long long nCapacity; // 0x10
};

struct Object_141319730
{
    Buffer_141319730 tFirst;   // 0x00
    char aPad18[0x10];         // 0x18
    Tagged14005F1C0 tCallback; // 0x28
    char aPad30[0x20];         // 0x30
    Buffer_141319730 tSecond;  // 0x50
};

// The parameters named u<n>_ are never read: they are inferred from the register choice alone.
// 0x0000000141319730
void sub_0000000141319730(Object_141319730* pObject, long long u1_, long long u2_, long long u3_)
{ Object_141319730* k_pObject = pObject;
    Tagged14005F1C0* pCallback = &k_pObject->tCallback;
    if (k_pObject->tSecond.nCapacity >= 0)
    {
        void* const pData = k_pObject->tSecond.pData;
        sub_0000000140B3AC60()->Free(pData);
    }
    Callable_141319730*& pTarget = *(Callable_141319730**)&pObject; pTarget = pCallback->bHeap ? (Callable_141319730*)(pCallback->nValue & ~1ull) : (Callable_141319730*)pCallback;
    if (pTarget)
    {
        pTarget->Destroy(false);
        sub_000000014005EF70(pCallback);
    }
    if (k_pObject->tFirst.nCapacity >= 0)
    {
        void*& pData = *(void**)&u3_; pData = k_pObject->tFirst.pData;
        sub_0000000140B3AC60()->Free(pData);
    }
}
