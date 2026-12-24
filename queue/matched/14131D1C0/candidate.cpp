// Gives the callable a new function object: builds it on the heap from tFunction, then trades it for the old one.
// iblis: std:c++17
#include <new>

struct PayloadInfo_14007FF80;
struct IPayload_14007FF80
{
    virtual void Destroy(int nFlags);
    virtual void Unknown08();
    virtual void GetInfo(PayloadInfo_14007FF80* pInfo);
    virtual void MoveTo(void* pWhere);
};

union Tagged14005F1C0 { unsigned char bHeap : 1; unsigned long long nValue; };
void sub_000000014005EF70(Tagged14005F1C0* pTagged);   // 0x000000014005EF70

// Bit 0 set: the slot holds a heap pointer (1 alone is empty); clear: the object lives in the slot itself.
struct Slot_14007FF80
{
    unsigned long long nValue;

    IPayload_14007FF80* Get()
    {
        return (*(unsigned char*)&nValue & 1) ? (IPayload_14007FF80*)(nValue & ~1ull) : (IPayload_14007FF80*)this;
    }
};
void sub_000000014007FF80(unsigned long long* pTo, const unsigned long long* pFrom);   // 0x000000014007FF80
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
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

inline void* AllocPayload_14007FF80(unsigned long long nSize) { return sub_0000000140B3AC60()->Allocate(nSize, 16); }

struct Handler_14131D1C0;
struct Payload_1412F4B00;

template <typename F> struct Callable_14131D1C0;
struct Payload_1412F4B00
{
    unsigned long long nValue;
    char aStorage[32];

    __forceinline Payload_1412F4B00() { nValue = 1; }
    __forceinline Payload_1412F4B00(Payload_1412F4B00&& other)
    {
        nValue = 1;
        sub_000000014007FF80(&nValue, &other.nValue);
    }

    template <typename F> __forceinline Payload_1412F4B00(F tFunction)
    {
        nValue = 1;
        void* pWhere;
        if (sizeof(Callable_14131D1C0<F>) <= sizeof(*this))
            pWhere = this;
        else
            pWhere = AllocPayload_14007FF80(sizeof(Callable_14131D1C0<F>));
        if (pWhere != this)
            nValue = (unsigned long long)pWhere | 1;
        new (pWhere) Callable_14131D1C0<F>(static_cast<F&&>(tFunction));
    }
    __forceinline ~Payload_1412F4B00() { Clear(); }
    __forceinline void Swap(Payload_1412F4B00& other) 
    {
        Payload_1412F4B00 tOther(static_cast<Payload_1412F4B00&&>(*this));
        *this = static_cast<Payload_1412F4B00&&>(other);
        other = static_cast<Payload_1412F4B00&&>(tOther);
    }
    __forceinline IPayload_14007FF80* Get() { return ((Slot_14007FF80*)this)->Get(); }
    __forceinline void Clear()
    {
        IPayload_14007FF80* pObject = Get();
        if (pObject)
        {
            pObject->Destroy(0);
            sub_000000014005EF70((Tagged14005F1C0*)this);
        }
    }
    Payload_1412F4B00& sub_000000014131D1C0(const Handler_14131D1C0& f);
    __forceinline Payload_1412F4B00& operator=(Payload_1412F4B00&& other)
    {
        Clear();
        sub_000000014007FF80(&nValue, &other.nValue);
        return *this;
    }
};
extern "C" int __cdecl _purecall();   // 0x00000001414E0E0C
// iblis: differs the compiler declares it this way itself

// The interface of the function objects a payload holds.
struct CallableBase_14131D1C0   // vtable 0x000000014162B7F8
{
    __forceinline CallableBase_14131D1C0() {}
    virtual void Destroy(int nFlags);   // 0x000000014005F160
    virtual void Invoke() = 0;
    virtual void GetInfo(PayloadInfo_14007FF80* pInfo) const = 0;
    virtual void MoveTo(void* pWhere) = 0;
    virtual void CopyTo(void* pWhere) const = 0;
};
// One function object behind that interface.
template <typename F> struct Callable_14131D1C0 : CallableBase_14131D1C0, F
{
    __forceinline Callable_14131D1C0(F&& other) : F(static_cast<F&&>(other)) {}
    void Destroy(int nFlags) override;
    void Invoke() override;
    void GetInfo(PayloadInfo_14007FF80* pInfo) const override;
    void MoveTo(void* pWhere) override;
    void CopyTo(void* pWhere) const override;
};

extern "C" long _InterlockedCompareExchange(long volatile* pDest, long nExchange, long nComparand);
#pragma intrinsic(_InterlockedCompareExchange)
struct RefCount_14131D1C0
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
struct Callback_14131D1C0
{
    void* aData[5];
    Callback_14131D1C0(const Callback_14131D1C0& other);   // 0x000000014007E0E0
};
struct Handler_1410A9C10;
void sub_00000001410A9C10(Handler_1410A9C10* pHandler);   // 0x00000001410A9C10
// The function object: a callable and an owner, locked while it is copied.
struct Handler_14131D1C0
{
    Callback_14131D1C0 tCallback;           // 0x00
    void* pObject;                          // 0x28
    RefCount_14131D1C0* pRep;               // 0x30

    __forceinline Handler_14131D1C0(const Handler_14131D1C0& other) : tCallback(other.tCallback), pObject(other.pObject)
    {
        RefCount_14131D1C0* const p = other.pRep;
        pRep = p;
        if (p && !p->IncrementIfNonZero())
            pObject = nullptr;
    }
    __forceinline ~Handler_14131D1C0() { sub_00000001410A9C10((Handler_1410A9C10*)this); }
};
template <> void Callable_14131D1C0<Handler_14131D1C0>::Destroy(int nFlags);   // 0x000000014131D9D0
template <> void Callable_14131D1C0<Handler_14131D1C0>::Invoke();   // 0x000000014131D910
template <> void Callable_14131D1C0<Handler_14131D1C0>::GetInfo(PayloadInfo_14007FF80* pInfo) const;   // 0x000000014007E920
template <> void Callable_14131D1C0<Handler_14131D1C0>::MoveTo(void* pWhere);   // 0x000000014131D870
template <> void Callable_14131D1C0<Handler_14131D1C0>::CopyTo(void* pWhere) const;   // 0x000000014131D880

// 0x000000014131D1C0
Payload_1412F4B00& Payload_1412F4B00::sub_000000014131D1C0(const Handler_14131D1C0& f)
{
    Payload_1412F4B00(Handler_14131D1C0(f)).Swap(*this);
    return *this;
}
