// Destroys the object's members in reverse order: the shared reference, then its two buffers.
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

struct Inner_1413B0990
{
    void* pData;
    unsigned long long nSize;
    long long nCapacity;

    ~Inner_1413B0990()
    {
        if (nCapacity >= 0)
        {
            void* p = pData;
            sub_0000000140BB4BD0()->Free(p);
        }
    }
};

struct RefCount_1413B0990
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    volatile long nUses;    // 0x08
    volatile long nWeaks;   // 0x0C
};

struct Shared_1413B0990
{
    void* pObject;
    RefCount_1413B0990* pRep;

    ~Shared_1413B0990()
    {
        RefCount_1413B0990* p = pRep;
        if (p)
        {
            if (_InterlockedExchangeAdd(&p->nUses, -1) == 1)
            {
                p->Destroy();
                long nWeaks = _InterlockedExchangeAdd(&p->nWeaks, -1);
                if (nWeaks - 1 == 0)
                    p->DeleteThis();
            }
        }
    }
};

struct Object_1413B0990
{
    Inner_1413B0990 tFirst;                 // 0x00
    char unk0x18[0x10];                     // 0x18
    Inner_1413B0990 tSecond;                // 0x28
    char unk0x40[0x18];                     // 0x40
    Shared_1413B0990 tShared;               // 0x58
    ~Object_1413B0990();
};

// 0x00000001413B0990
Object_1413B0990::~Object_1413B0990()
{
}
