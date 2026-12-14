// Destructor body: tears down the small-buffer callback, frees the owned buffer through the default allocator when
// its capacity is not negative, then drops a weak reference on the shared control block.
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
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

class RefCount_000000014006BF60
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();

    long volatile nUses;    // 0x08
    long volatile nWeaks;   // 0x0C
};

struct Callable_14134A960
{
    virtual void Destroy(bool bFree) = 0;
};

union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005F1C0(Tagged14005F1C0* pTagged);   // 0x000000014005F1C0

struct Object_14134A960
{
    char aHeader[0x18];                         // 0x00
    RefCount_000000014006BF60* pRefCount;       // 0x18
    void* pBuffer;                              // 0x20
    long long nSize;                            // 0x28
    long long nCapacity;                        // 0x30
    Tagged14005F1C0 tCallback;                  // 0x38
};

// 0x000000014134A960
void sub_000000014134A960(Object_14134A960* pObject)
{
    Callable_14134A960* pTarget = pObject->tCallback.bHeap ? (Callable_14134A960*)(pObject->tCallback.nValue & ~1ull) : (Callable_14134A960*)&pObject->tCallback;
    if (pTarget)
    {
        pTarget->Destroy(false);
        sub_000000014005F1C0(&pObject->tCallback);
    }
    if (pObject->nCapacity >= 0)
    {
        void* pBuffer = pObject->pBuffer;
        sub_0000000140BB4BD0()->Free(pBuffer);
        pObject->pBuffer = 0;
    }
    RefCount_000000014006BF60* pRefCount = pObject->pRefCount;
    if (pRefCount && _InterlockedExchangeAdd(&pRefCount->nWeaks, -1) == 1)
        pRefCount->DeleteThis();
}
