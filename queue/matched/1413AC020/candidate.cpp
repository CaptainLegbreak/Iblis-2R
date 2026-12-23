// Gives the callable a new function object: builds it on the heap from tFunction, then trades it for the old one.
// iblis: std:c++17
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

template <typename F> struct Callable_1413AC020;
struct Payload_1413832F0
{
    unsigned long long nValue;
    char aStorage[32];

    __forceinline Payload_1413832F0() { nValue = 1; }
    __forceinline Payload_1413832F0(Payload_1413832F0&& other)
    {
        nValue = 1;
        sub_000000014008F8C0(&nValue, &other.nValue);
    }

    template <typename F> __forceinline Payload_1413832F0(F tFunction)
    {
        nValue = 1;
        void* pWhere;
        if (sizeof(Callable_1413AC020<F>) <= sizeof(*this))
            pWhere = this;
        else
            pWhere = AllocPayload_14008F8C0(sizeof(Callable_1413AC020<F>));
        if (pWhere != this)
            nValue = (unsigned long long)pWhere | 1;
        new (pWhere) Callable_1413AC020<F>(static_cast<F&&>(tFunction));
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
    Payload_1413832F0& sub_00000001413AC020(const Handler_1413AC020& f);
    __forceinline Payload_1413832F0& operator=(Payload_1413832F0&& other)
    {
        Clear();
        sub_000000014008F8C0(&nValue, &other.nValue);
        return *this;
    }
};
extern "C" int __cdecl _purecall();   // 0x000000014156F44C
// iblis: differs the compiler declares it this way itself

// The interface of the function objects a payload holds.
struct CallableBase_1413AC020   // vtable 0x0000000141717548
{
    __forceinline CallableBase_1413AC020() {}
    virtual void Destroy(int nFlags);   // 0x000000014005F380
    virtual void Invoke() = 0;
    virtual void GetInfo(PayloadInfo_14008F8C0* pInfo) const = 0;
    virtual void MoveTo(void* pWhere) = 0;
    virtual void CopyTo(void* pWhere) const = 0;
};
// One function object behind that interface.
template <typename F> struct Callable_1413AC020 : CallableBase_1413AC020, F
{
    __forceinline Callable_1413AC020(F&& other) : F(static_cast<F&&>(other)) {}
    void Destroy(int nFlags) override;
    void Invoke() override;
    void GetInfo(PayloadInfo_14008F8C0* pInfo) const override;
    void MoveTo(void* pWhere) override;
    void CopyTo(void* pWhere) const override;
};

extern "C" long _InterlockedCompareExchange(long volatile* pDest, long nExchange, long nComparand);
#pragma intrinsic(_InterlockedCompareExchange)
struct RefCount_1413AC020
{
    void** pVtbl;                           // 0x00
    volatile long nUses;                    // 0x08
    long nWeaks;                            // 0x0C

    __forceinline bool IncrementIfNonZero()
    {
        long nCount = nUses;
        while (nCount != 0)
        {
            long nOld = _InterlockedCompareExchange(&nUses, nCount + 1, nCount);
            if (nOld == nCount)
                return true;
            nCount = nOld;
        }
        return false;
    }
};
struct Callback_1413AC020
{
    void* aData[5];
    Callback_1413AC020(const Callback_1413AC020& other);   // 0x000000014008D6F0
};
struct Handler_14112E340;
void sub_000000014112E340(Handler_14112E340* pHandler);   // 0x000000014112E340
// The function object: a callable and an owner, locked while it is copied.
struct Handler_1413AC020
{
    Callback_1413AC020 tCallback;           // 0x00
    void* pObject;                          // 0x28
    RefCount_1413AC020* pRep;               // 0x30

    __forceinline Handler_1413AC020(const Handler_1413AC020& other) : tCallback(other.tCallback), pObject(other.pObject)
    {
        RefCount_1413AC020* const p = other.pRep;
        pRep = p;
        if (p && !p->IncrementIfNonZero())
            pObject = nullptr;
    }
    __forceinline ~Handler_1413AC020() { sub_000000014112E340((Handler_14112E340*)this); }
};
template <> void Callable_1413AC020<Handler_1413AC020>::Destroy(int nFlags);   // 0x00000001413AC810
template <> void Callable_1413AC020<Handler_1413AC020>::Invoke();   // 0x00000001413AC750
template <> void Callable_1413AC020<Handler_1413AC020>::GetInfo(PayloadInfo_14008F8C0* pInfo) const;   // 0x000000014008E3A0
template <> void Callable_1413AC020<Handler_1413AC020>::MoveTo(void* pWhere);   // 0x00000001413AC6B0
template <> void Callable_1413AC020<Handler_1413AC020>::CopyTo(void* pWhere) const;   // 0x00000001413AC6C0

// 0x00000001413AC020
Payload_1413832F0& Payload_1413832F0::sub_00000001413AC020(const Handler_1413AC020& f)
{
    Payload_1413832F0(Handler_1413AC020(f)).Swap(*this);
    return *this;
}
