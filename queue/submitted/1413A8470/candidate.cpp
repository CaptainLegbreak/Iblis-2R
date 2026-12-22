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
IAllocator_415AEB00* sub_0000000140BB4BD0(); // 0x0000000140BB4BD0

struct Callable_1413A8470
{
    virtual void Destroy(bool bFree) = 0;
};

union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005F1C0(Tagged14005F1C0* pTagged); // 0x000000014005F1C0

struct Buffer_1413A8470
{
    void* pData;         // 0x00
    long long nSize;     // 0x08
    long long nCapacity; // 0x10
};

struct Object_1413A8470
{
    Buffer_1413A8470 tFirst;   // 0x00
    char aPad18[0x10];         // 0x18
    Tagged14005F1C0 tCallback; // 0x28
    char aPad30[0x20];         // 0x30
    Buffer_1413A8470 tSecond;  // 0x50
};

// The parameters named u<n>_ are never read: they are inferred from the register choice alone.
// 0x00000001413A8470
void sub_00000001413A8470(Object_1413A8470* pObject, long long u1_, long long u2_, long long u3_)
{ Object_1413A8470* k_pObject = pObject;
    Tagged14005F1C0* pCallback = &k_pObject->tCallback;
    if (k_pObject->tSecond.nCapacity >= 0)
    {
        void* const pData = k_pObject->tSecond.pData;
        sub_0000000140BB4BD0()->Free(pData);
    }
    Callable_1413A8470*& pTarget = *(Callable_1413A8470**)&pObject; pTarget = pCallback->bHeap ? (Callable_1413A8470*)(pCallback->nValue & ~1ull) : (Callable_1413A8470*)pCallback;
    if (pTarget)
    {
        pTarget->Destroy(false);
        sub_000000014005F1C0(pCallback);
    }
    if (k_pObject->tFirst.nCapacity >= 0)
    {
        void*& pData = *(void**)&u3_; pData = k_pObject->tFirst.pData;
        sub_0000000140BB4BD0()->Free(pData);
    }
}
