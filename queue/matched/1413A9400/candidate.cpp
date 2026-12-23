// iblis: std:c++17
#include <atomic>
#include <new>

struct PayloadInfo_14008F8C0;
struct IPayload_14008F8C0
{
    virtual void Destroy(int nFlags);
    virtual void Unknown08();
    virtual void GetInfo(PayloadInfo_14008F8C0* pInfo);
    virtual void MoveTo(void* pWhere);
};

union Tagged14005F1C0 { unsigned char bHeap : 1; unsigned long long nValue; };
void sub_000000014005F1C0(Tagged14005F1C0* pTagged);   // 0x000000014005F1C0

// Bit 0 set: the slot holds a heap pointer (1 alone is empty); clear: the object lives in the slot itself.
struct Slot_14008F8C0
{
    unsigned long long nValue;

    IPayload_14008F8C0* Get()
    {
        return (*(unsigned char*)&nValue & 1) ? (IPayload_14008F8C0*)(nValue & ~1ull) : (IPayload_14008F8C0*)this;
    }
};
void sub_000000014008F8C0(unsigned long long* pTo, const unsigned long long* pFrom);   // 0x000000014008F8C0
// iblis: differs it returns pTo, which no caller here uses

// A callable: a function object of up to 40 bytes stored in place, or a pointer to one on the heap.
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

inline void* AllocPayload_14008F8C0(unsigned long long nSize) { return sub_0000000140BB4BD0()->Allocate(nSize, 16); }

struct Handler_1413AC020;
struct Payload_1413832F0;

struct Payload_1413832F0
{
    unsigned long long nValue;
    char aStorage[32];

    __forceinline Payload_1413832F0() { for (int i = 0; i < 4; ++i) reinterpret_cast<unsigned long long*>(aStorage)[i] = 0; nValue = 1; }
    __forceinline Payload_1413832F0(Payload_1413832F0&& other)
    {
        nValue = 1;
        sub_000000014008F8C0(&nValue, &other.nValue);
    }

    __forceinline ~Payload_1413832F0() { Clear(); }
    __forceinline void Swap(Payload_1413832F0& other) 
    {
        Payload_1413832F0 tOther(static_cast<Payload_1413832F0&&>(*this));
        *this = static_cast<Payload_1413832F0&&>(other);
        other = static_cast<Payload_1413832F0&&>(tOther);
    }
    __forceinline IPayload_14008F8C0* Get() { return ((Slot_14008F8C0*)this)->Get(); }
    __forceinline void Clear()
    {
        IPayload_14008F8C0* pObject = Get();
        if (pObject)
        {
            pObject->Destroy(0);
            sub_000000014005F1C0((Tagged14005F1C0*)this);
        }
    }
    Payload_1413832F0& sub_00000001413AC020(const Handler_1413AC020& f);   // 0x00000001413AC020
    __forceinline Payload_1413832F0& operator=(Payload_1413832F0&& other)
    {
        Clear();
        sub_000000014008F8C0(&nValue, &other.nValue);
        return *this;
    }
};
extern "C" long _InterlockedCompareExchange(long volatile* pDest, long nExchange, long nComparand);
#pragma intrinsic(_InterlockedCompareExchange)
extern "C" long _InterlockedExchangeAdd(long volatile* pDest, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)
extern "C" long _InterlockedDecrement(long volatile* pDest);
#pragma intrinsic(_InterlockedDecrement)
struct RefCount_1413AC020
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    std::atomic<int> nUses;                 // 0x08
    std::atomic<int> nWeaks;                // 0x0C

    __forceinline bool IncrementIfNonZero()
    {
        int nCount = nUses.load(std::memory_order_relaxed);
        while (nCount != 0)
        {
            if (nUses.compare_exchange_weak(nCount, nCount + 1))
                return true;
        }
        return false;
    }
    __forceinline void Decref()
    {
        if (nUses.fetch_sub(1) == 1)
        {
            Destroy();
            if (nWeaks.fetch_sub(1) - 1 == 0)
                DeleteThis();
        }
    }
};
struct Callback_1413AC020 : Payload_1413832F0
{
    Callback_1413AC020(const Callback_1413AC020& other);   // 0x000000014008D6F0
    __forceinline ~Callback_1413AC020() {}
};
struct Bound_1413A9400
{
    void* pObject;                          // 0x00
    RefCount_1413AC020* pRep;               // 0x08
};
// The function object: a callable and an owner, locked while it is copied.
struct Handler_1413AC020
{
    Callback_1413AC020 tCallback;           // 0x00
    void* pObject;                          // 0x28
    RefCount_1413AC020* pRep;               // 0x30

    __forceinline Handler_1413AC020(const Callback_1413AC020& tFunction, const Bound_1413A9400& tOwner) : tCallback(tFunction), pObject(tOwner.pObject)
    {
        pRep = tOwner.pRep;
        if (pRep && !pRep->IncrementIfNonZero())
            pObject = nullptr;
    }
    __forceinline ~Handler_1413AC020()
    {
        if (pRep)
            pRep->Decref();
    }
};
struct List_1413A9400
{
    void* pFirst = nullptr;
    void* pLast = nullptr;
    void* pEnd = nullptr;
};
struct TaskBase_1413A9400
{
    Payload_1413832F0 tFirst;               // 0x000
    Payload_1413832F0 tSecond;              // 0x028
    Payload_1413832F0 tThird;               // 0x050
    Payload_1413832F0 tDone;                // 0x078
    void* pSource;                          // 0x0A0
    bool bA8;                               // 0x0A8
    void* pB0;                              // 0x0B0
    void* pB8;                              // 0x0B8
    void* pC0;                              // 0x0C0
    void* pC8;                              // 0x0C8
    void* pD0;                              // 0x0D0
    bool bD8;                               // 0x0D8
    void* pE0;                              // 0x0E0
    void* pE8;                              // 0x0E8

    __forceinline TaskBase_1413A9400(const Callback_1413AC020& tFunction, const Bound_1413A9400& tOwner);
};

inline TaskBase_1413A9400::TaskBase_1413A9400(const Callback_1413AC020& tFunction, const Bound_1413A9400& tOwner)
    : pSource(static_cast<char*>(tOwner.pObject) + 0x28), bA8(false), pB0(nullptr), pB8(nullptr), pC0(nullptr), pC8(nullptr), pD0(nullptr), bD8(false), pE0(nullptr), pE8(nullptr)
{
    tDone.sub_00000001413AC020(Handler_1413AC020(tFunction, tOwner));
}
// The same, with a count of its own.
struct Task_1413A9400 : TaskBase_1413A9400
{
    std::atomic<int> nF0;                     // 0x0F0

    Task_1413A9400(const Callback_1413AC020& tFunction, const Bound_1413A9400& tOwner);
};

// 0x00000001413A9400
Task_1413A9400::Task_1413A9400(const Callback_1413AC020& tFunction, const Bound_1413A9400& tOwner) : TaskBase_1413A9400(tFunction, tOwner)
{
}
