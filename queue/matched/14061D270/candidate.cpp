// 0x000000014061D270  destroys the state held at +0x10: clears it, then frees its arrays and drops its shared and owned parts
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

struct IAllocator_415AEB00 { virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3(); virtual void Free(void*); };
IAllocator_415AEB00* sub_0000000140BB4BD0(); // 0x0000000140BB4BD0

struct Owned_14062AD00;
struct Resource_1406435A0
{
    void Release();   // 0x00000001406435A0
};

struct Array_14061D270
{
    void* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10

    ~Array_14061D270()
    {
        if (nCapacity >= 0)
        {
            void* pOld = pData;
            sub_0000000140BB4BD0()->Free(pOld);
            pData = nullptr;
        }
    }
};

struct RefCount_14061D270
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();

    long volatile nUses;    // 0x08
    long volatile nWeaks;   // 0x0C
};

struct SharedPtr_14061D270
{
    void* pObject;                          // 0x00
    RefCount_14061D270* pRefCount;          // 0x08

    ~SharedPtr_14061D270()
    {
        RefCount_14061D270* pCount = pRefCount;
        if (pCount && _InterlockedExchangeAdd(&pCount->nUses, -1) == 1)
        {
            pCount->Destroy();
            long nWeaks = _InterlockedExchangeAdd(&pCount->nWeaks, -1);
            if (nWeaks - 1 == 0)
                pCount->DeleteThis();
        }
    }
};

struct OwnedPtr_14061D270
{
    Owned_14062AD00* p;

    ~OwnedPtr_14061D270()
    {
        if (p)
            reinterpret_cast<Resource_1406435A0*>(p)->Release();
    }
};

struct State_14061D270
{
    char pad000[0xE0];
    Array_14061D270 tFirst;                 // 0x0E0
    char pad0F8[0x2A0 - 0xF8];
    OwnedPtr_14061D270 tOwned;              // 0x2A0
    char pad2A8[8];
    SharedPtr_14061D270 tShared;            // 0x2B0
    char pad2C0[0x10];
    Array_14061D270 tSecond;                // 0x2D0
    Array_14061D270 tThird;                 // 0x2E8
    Array_14061D270 tFourth;                // 0x300

    ~State_14061D270();
};
struct Object_1406443C0;
void sub_00000001406443C0(Object_1406443C0* self);   // 0x00000001406443C0

State_14061D270::~State_14061D270()
{
    sub_00000001406443C0(reinterpret_cast<Object_1406443C0*>(this));
}

struct Holder_14061D270
{
    char pad00[0x10];
    State_14061D270 tState;                 // 0x10

    ~Holder_14061D270();
};

// 0x000000014061D270
Holder_14061D270::~Holder_14061D270()
{
}
