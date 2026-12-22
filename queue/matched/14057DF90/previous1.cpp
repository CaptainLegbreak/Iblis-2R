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
void sub_000000014091E930(void* pObject);   // 0x000000014091E930
// iblis: differs releases the object passed in rcx; the tree declares it with no parameters

struct RefCount_14057DF90
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();

    volatile long nUses;                    // 0x08
    volatile long nWeaks;                   // 0x0C

    void Decwref()
    {
        long nOld = _InterlockedExchangeAdd(&nWeaks, -1);
        if (nOld - 1 == 0)
            DeleteThis();
    }

    void Decref()
    {
        if (_InterlockedExchangeAdd(&nUses, -1) == 1)
        {
            Destroy();
            Decwref();
        }
    }
};

struct RefCount_140548190;
struct SharedPtr_140548190
{
    void* pObject;                          // 0x00
    RefCount_140548190* pRep;               // 0x08
};
void sub_0000000140548190(SharedPtr_140548190* pBegin, SharedPtr_140548190* pEnd);   // 0x0000000140548190

// An object released through sub_000000014091E930.
struct Owned_14057DF90
{
    void* pObject;
    ~Owned_14057DF90()
    {
        if (pObject)
            sub_000000014091E930(pObject);
    }
};

struct Shared_14057DF90
{
    void* pObject;                          // 0x00
    RefCount_14057DF90* pRep;               // 0x08
    ~Shared_14057DF90()
    {
        if (pRep)
            pRep->Decref();
    }
};

// An array of shared pointers it owns unless its capacity is negative.
struct SharedArray_14057DF90
{
    SharedPtr_140548190* pData;             // 0x00
    unsigned long long nCount;              // 0x08
    long long nCapacity;                    // 0x10
    ~SharedArray_14057DF90()
    {
        sub_0000000140548190(pData, pData + nCount);
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
            pData = nullptr;
        }
    }
};

struct Element_14057DF90
{
    void* p00;                              // 0x00
    Owned_14057DF90 tOwned;                 // 0x08
    char pad10[0x10];
    Shared_14057DF90 tShared;               // 0x20
    char pad30[0x08];
    SharedArray_14057DF90 tItems;           // 0x38
    char pad50[0x80];

    ~Element_14057DF90();
};

// Destroys an element: its shared items, its shared pointer and the object it owns.
// 0x000000014057DF90
Element_14057DF90::~Element_14057DF90()
{
}
