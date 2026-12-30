// iblis: std:c++17
struct IAllocator_415AEB00
{
    virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
extern "C" long _InterlockedExchangeAdd(long volatile* pTarget, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)
struct IRefCount
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    volatile long nUses;                    // 0x08
    volatile long nWeaks;                   // 0x0c

    __forceinline void Release()
    {
        if (_InterlockedExchangeAdd(&nUses, -1) == 1)
        {
            Destroy();
            const long nLeft = _InterlockedExchangeAdd(&nWeaks, -1);
            if (nLeft - 1 == 0)
                DeleteThis();
        }
    }
};
struct Shared
{
    void* pObject;                          // 0x00
    IRefCount* pRep;                        // 0x08

    __forceinline ~Shared()
    {
        IRefCount* const& rCount = pRep;
        IRefCount* const pCount = rCount;
        if (pCount)
            pCount->Release();
    }
    __forceinline void Reset()
    {
        IRefCount* const pOld = pRep;
        pObject = nullptr;
        pRep = nullptr;
        if (pOld)
            pOld->Release();
    }
};
// An array whose memory is its own unless the capacity's top bit is set.
struct Array
{
    void* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10

    __forceinline ~Array()
    {
        if (nCapacity >= 0)
        {
            void* const p = pData;
            sub_0000000140B3AC60()->Free(p);
            pData = nullptr;
        }
    }
};
extern const char g_000000014165B6A8[];   // 0x000000014165B6A8
extern const char g_000000014165B908[];   // 0x000000014165B908
struct ObjectBase
{
    const void* pVtbl;                      // 0x00
    void* p08;                              // 0x08
    Array tName;                            // 0x10
    char a28[0x10];                         // 0x28

    __forceinline ~ObjectBase() { pVtbl = g_000000014165B6A8; }
};
struct Flag
{
    char bSet;

    __forceinline ~Flag() { bSet = 0; }
};
struct Owner;
void sub_0000000140676750(Owner* self);   // 0x0000000140676750
void sub_0000000140674EE0(void* pRegistry, void* pObject);   // 0x0000000140674EE0
struct Tracked : ObjectBase
{
    Shared tRegistry;                       // 0x38
    char a48[0xbc - 0x48];
    Flag tReady;                            // 0xbc
    char abd[3];
    Shared tSource;                         // 0xc0
    Array tItems;                           // 0xd0

    void sub_00000001406986E0();
};

// Destructor: leaves its registry and lets go of what it holds.
// 0x00000001406986E0
void Tracked::sub_00000001406986E0()
{
    pVtbl = g_000000014165B908;
    sub_0000000140674EE0(tRegistry.pObject, this);
    sub_0000000140676750(reinterpret_cast<Owner*>(this));
    tRegistry.Reset();
    this->~Tracked();
}
