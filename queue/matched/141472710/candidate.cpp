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

struct Inner_141472710
{
    void* pData;
    unsigned long long nSize;
    long long nCapacity;

    ~Inner_141472710()
    {
        if (nCapacity >= 0)
        {
            void* p = pData;
            sub_0000000140B3AC60()->Free(p);
        }
    }
};

class RefCount_141472710
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();

    long volatile nUses;    // 0x08
    long volatile nWeaks;   // 0x0C

    void DecWeakRef()
    {
        long nCount = _InterlockedExchangeAdd(&nWeaks, -1);
        if (nCount - 1 == 0)
            DeleteThis();
    }

    void DecRef()
    {
        if (_InterlockedExchangeAdd(&nUses, -1) == 1)
        {
            Destroy();
            DecWeakRef();
        }
    }
};

struct SharedPtr_141472710
{
    void* pObject;                  // 0x00
    RefCount_141472710* pRefCount;  // 0x08

    ~SharedPtr_141472710()
    {
        if (pRefCount)
            pRefCount->DecRef();
    }
};

struct Outer_141472710
{
    Inner_141472710 tFirst;         // 0x00
    char pad18[0x10];               // 0x18
    Inner_141472710 tSecond;        // 0x28
    char pad40[0x10];               // 0x40
    SharedPtr_141472710 tShared;    // 0x50

    ~Outer_141472710();
};

// 0x0000000141472710
Outer_141472710::~Outer_141472710()
{
}
