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
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct RefCount_14131A320
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    volatile long nUses;    // 0x08
    volatile long nWeaks;   // 0x0C
};

// A growable buffer; a negative capacity means the storage is not owned.
struct Buffer_14131A320
{
    void* pData;
    long long nSize;
    long long nCapacity;

    ~Buffer_14131A320()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
    }
};

struct WeakPtr_14131A320
{
    void* pObject;
    RefCount_14131A320* pRep;

    ~WeakPtr_14131A320()
    {
        RefCount_14131A320* pCount = pRep;
        if (pCount && _InterlockedExchangeAdd(&pCount->nWeaks, -1) == 1)
            pCount->DeleteThis();
    }
};

struct Object_14131A320
{
    char unk0x00[0x10];
    Buffer_14131A320 tFirst;                // 0x10
    char unk0x28[0x38 - 0x28];
    WeakPtr_14131A320 tWeak;                // 0x38
    Buffer_14131A320 tSecond;               // 0x48
};

// Destroys the members: the second buffer, the weak reference, then the first buffer.
// 0x000000014131A320
void sub_000000014131A320(Object_14131A320* pThis)
{
    pThis->tSecond.~Buffer_14131A320();
    pThis->tWeak.~WeakPtr_14131A320();
    pThis->tFirst.~Buffer_14131A320();
}
