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

struct RefCount_1413A9060
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    volatile long nUses;    // 0x08
    volatile long nWeaks;   // 0x0C
};

// A growable buffer; a negative capacity means the storage is not owned.
struct Buffer_1413A9060
{
    void* pData;
    long long nSize;
    long long nCapacity;

    ~Buffer_1413A9060()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
    }
};

struct WeakPtr_1413A9060
{
    void* pObject;
    RefCount_1413A9060* pRep;

    ~WeakPtr_1413A9060()
    {
        RefCount_1413A9060* pCount = pRep;
        if (pCount && _InterlockedExchangeAdd(&pCount->nWeaks, -1) == 1)
            pCount->DeleteThis();
    }
};

struct Object_1413A9060
{
    char unk0x00[0x10];
    Buffer_1413A9060 tFirst;                // 0x10
    char unk0x28[0x38 - 0x28];
    WeakPtr_1413A9060 tWeak;                // 0x38
    Buffer_1413A9060 tSecond;               // 0x48
};

// Destroys the members: the second buffer, the weak reference, then the first buffer.
// 0x00000001413A9060
void sub_00000001413A9060(Object_1413A9060* pThis)
{
    pThis->tSecond.~Buffer_1413A9060();
    pThis->tWeak.~WeakPtr_1413A9060();
    pThis->tFirst.~Buffer_1413A9060();
}
