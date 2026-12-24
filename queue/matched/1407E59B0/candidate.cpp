// Destructor: drops the weak reference held at +0x40, then the shared reference held at +0x18.
#include <atomic>
#include <intrin.h>
#pragma intrinsic(_InterlockedExchangeAdd)
#pragma intrinsic(_InterlockedDecrement)

struct RefCount_1407E59B0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    volatile long nUses;  // 0x08
    volatile long nWeaks; // 0x0C
};

struct SharedPtr_1407E59B0
{
    void* pObject;
    RefCount_1407E59B0* pRep;

    ~SharedPtr_1407E59B0()
    {
        RefCount_1407E59B0* pLocal = pRep;
        if (pLocal && (*(std::atomic<int>*)(&pLocal->nUses)).fetch_sub(1) == 1)
        {
            pLocal->Destroy();
            if (((*(std::atomic<int>*)(&pLocal->nWeaks)).fetch_sub(1) - 1) == 0)
                pLocal->DeleteThis();
        }
    }
};

struct WeakPtr_1407E59B0
{
    void* pObject;
    RefCount_1407E59B0* pRep;

    ~WeakPtr_1407E59B0()
    {
        RefCount_1407E59B0* pLocal = pRep;
        if (pLocal && (*(std::atomic<int>*)(&pLocal->nWeaks)).fetch_sub(1) == 1)
            pLocal->DeleteThis();
    }
};

extern const char g_000000014166C918[]; // 0x000000014166C918

struct Object_1407E59B0
{
    const void* pVtbl; // 0x00
    char aUnk08[0x10 - 0x08];
    SharedPtr_1407E59B0 tShared; // 0x10
    char aUnk20[0x38 - 0x20];
    WeakPtr_1407E59B0 tWeak; // 0x38
    ~Object_1407E59B0();
};

// 0x00000001407E59B0
Object_1407E59B0::~Object_1407E59B0()
{
    pVtbl = g_000000014166C918;
}
