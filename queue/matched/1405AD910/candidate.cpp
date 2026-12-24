// 0x00000001405AD910  destroys the state held at +0x10: clears it, then frees its arrays and drops its shared and owned parts
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

struct IAllocator_415AEB00 { virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3(); virtual void Free(void*); };
IAllocator_415AEB00* sub_0000000140B3AC60(); // 0x0000000140B3AC60

struct Owned_1405BB390;
struct Resource_1405D3C30
{
    void Release();   // 0x00000001405D3C30
};

struct Array_1405AD910
{
    void* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10

    ~Array_1405AD910()
    {
        if (nCapacity >= 0)
        {
            void* pOld = pData;
            sub_0000000140B3AC60()->Free(pOld);
            pData = nullptr;
        }
    }
};

struct RefCount_1405AD910
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();

    long volatile nUses;    // 0x08
    long volatile nWeaks;   // 0x0C
};

struct SharedPtr_1405AD910
{
    void* pObject;                          // 0x00
    RefCount_1405AD910* pRefCount;          // 0x08

    ~SharedPtr_1405AD910()
    {
        RefCount_1405AD910* pCount = pRefCount;
        if (pCount && _InterlockedExchangeAdd(&pCount->nUses, -1) == 1)
        {
            pCount->Destroy();
            long nWeaks = _InterlockedExchangeAdd(&pCount->nWeaks, -1);
            if (nWeaks - 1 == 0)
                pCount->DeleteThis();
        }
    }
};

struct OwnedPtr_1405AD910
{
    Owned_1405BB390* p;

    ~OwnedPtr_1405AD910()
    {
        if (p)
            reinterpret_cast<Resource_1405D3C30*>(p)->Release();
    }
};

struct State_1405AD910
{
    char pad000[0xE0];
    Array_1405AD910 tFirst;                 // 0x0E0
    char pad0F8[0x2A0 - 0xF8];
    OwnedPtr_1405AD910 tOwned;              // 0x2A0
    char pad2A8[8];
    SharedPtr_1405AD910 tShared;            // 0x2B0
    char pad2C0[0x10];
    Array_1405AD910 tSecond;                // 0x2D0
    Array_1405AD910 tThird;                 // 0x2E8
    Array_1405AD910 tFourth;                // 0x300

    ~State_1405AD910();
};
struct Object_1405D4A50;
void sub_00000001405D4A50(Object_1405D4A50* self);   // 0x00000001405D4A50

State_1405AD910::~State_1405AD910()
{
    sub_00000001405D4A50(reinterpret_cast<Object_1405D4A50*>(this));
}

struct Holder_1405AD910
{
    char pad00[0x10];
    State_1405AD910 tState;                 // 0x10

    ~Holder_1405AD910();
};

// 0x00000001405AD910
Holder_1405AD910::~Holder_1405AD910()
{
}
