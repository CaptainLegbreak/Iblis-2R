extern "C" long _InterlockedExchangeAdd(long volatile* pnValue, long nAdd);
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

union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005EF70(Tagged14005F1C0* pTagged);   // 0x000000014005EF70

struct RefCount_1413031B0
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

struct SharedPtr_1413031B0
{
    void* pObject;                          // 0x00
    RefCount_1413031B0* pRep;               // 0x08

    ~SharedPtr_1413031B0()
    {
        if (pRep)
            pRep->Decref();
    }
};

// A string with a 16-character buffer; a negative capacity means the storage is not owned.
struct String_1413031B0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10
    char aBuffer[16];                       // 0x18

    ~String_1413031B0()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
    }
};

struct Polymorphic_1413031B0
{
    virtual void Destroy(int nFlags);
};

// An object kept either in place or on the heap; bit 0 of the first word marks the heap pointer.
struct Boxed_1413031B0
{
    Tagged14005F1C0 tStorage;

    Polymorphic_1413031B0* Get()
    {
        return tStorage.bHeap ? reinterpret_cast<Polymorphic_1413031B0*>(tStorage.nValue & ~1ull)
                              : reinterpret_cast<Polymorphic_1413031B0*>(&tStorage);
    }
    ~Boxed_1413031B0()
    {
        Polymorphic_1413031B0* pObject = Get();
        if (pObject)
        {
            pObject->Destroy(0);
            sub_000000014005EF70(&tStorage);
        }
    }
};

struct Record_1413031B0
{
    char a00[0x10];
    SharedPtr_1413031B0 tShared;            // 0x10
    char a20[0x18];
    String_1413031B0 tFirst;                // 0x38
    String_1413031B0 tSecond;               // 0x60
    String_1413031B0 tThird;                // 0x88
    Boxed_1413031B0 tBoxed;                 // 0xB0

    ~Record_1413031B0();
};

// Destructor: destroys the boxed object, the three strings and the shared pointer, in reverse order.
// 0x00000001413031B0
Record_1413031B0::~Record_1413031B0()
{
}
