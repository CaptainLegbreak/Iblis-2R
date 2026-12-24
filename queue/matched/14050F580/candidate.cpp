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
void Release(void* pObject);   // 0x00000001408AD340
// iblis: differs releases the object passed in rcx; the tree declares it with no parameters

struct RefCount_14050F580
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

struct RefCount_1404D9940;
struct SharedPtr_1404D9940
{
    void* pObject;                          // 0x00
    RefCount_1404D9940* pRep;               // 0x08
};
void sub_00000001404D9940(SharedPtr_1404D9940* pBegin, SharedPtr_1404D9940* pEnd);   // 0x00000001404D9940

// An object released through Release.
struct Owned_14050F580
{
    void* pObject;
    ~Owned_14050F580()
    {
        if (pObject)
            Release(pObject);
    }
};

struct Shared_14050F580
{
    void* pObject;                          // 0x00
    RefCount_14050F580* pRep;               // 0x08
    ~Shared_14050F580()
    {
        if (pRep)
            pRep->Decref();
    }
};

// An array of shared pointers it owns unless its capacity is negative.
struct SharedArray_14050F580
{
    SharedPtr_1404D9940* pData;             // 0x00
    unsigned long long nCount;              // 0x08
    long long nCapacity;                    // 0x10
    ~SharedArray_14050F580()
    {
        sub_00000001404D9940(pData, pData + nCount);
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
            pData = nullptr;
        }
    }
};

struct Element_14050F580
{
    void* p00;                              // 0x00
    Owned_14050F580 tOwned;                 // 0x08
    char pad10[0x10];
    Shared_14050F580 tShared;               // 0x20
    char pad30[0x08];
    SharedArray_14050F580 tItems;           // 0x38
    char pad50[0x80];

    ~Element_14050F580();
};

// Destroys an element: its shared items, its shared pointer and the object it owns.
// 0x000000014050F580
Element_14050F580::~Element_14050F580()
{
}
