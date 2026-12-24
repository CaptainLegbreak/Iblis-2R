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
struct IAllocator_415AEB00;
struct IAllocatorVtbl_85FD60
{
    void* pSlots[4];
    void (*Free)(IAllocator_415AEB00* pThis, void* pMemory);
};
struct IAllocator_415AEB00
{
    IAllocatorVtbl_85FD60* pVtbl;
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

inline void* AllocPayload_14007FF80(unsigned long long nSize)
{
    IAllocator_415AEB00* pAllocator = sub_0000000140B3AC60();
    void* (*pfnAlloc)(IAllocator_415AEB00*, unsigned long long, unsigned long long) = (void* (*)(IAllocator_415AEB00*, unsigned long long, unsigned long long))pAllocator->pVtbl->pSlots[1];
    return pfnAlloc(pAllocator, nSize, 16);
}

struct Payload_1412F4B00;
struct PayloadSlot_141095C00;
void sub_0000000141095C00(PayloadSlot_141095C00* pThis, PayloadSlot_141095C00* pOther);   // 0x0000000141095C00

template <typename F> struct Callable_14136E2A0;
struct Payload_1412F4B00
{
    unsigned long long nValue;
    char aStorage[32];

    __forceinline Payload_1412F4B00() { nValue = 1; }
    Payload_1412F4B00(const Payload_1412F4B00& other);   // 0x000000014007E0E0

    // Owns the storage of a function object until the object has been constructed in it.
    struct Storage
    {
        void* pWhere;
        void* pInPlace;

        __forceinline Storage(void* p, void* pSlot) : pWhere(p), pInPlace(pSlot) {}
        __forceinline ~Storage()
        {
            if (pWhere && pWhere != pInPlace)
            {
                IAllocator_415AEB00* pAllocator = sub_0000000140B3AC60();
                pAllocator->pVtbl->Free(pAllocator, pWhere);
            }
        }
        __forceinline void Release() { pWhere = nullptr; }
    };
    template <typename F> __forceinline Payload_1412F4B00(F tFunction)
    {
        nValue = 1;
        void* pWhere;
        if (sizeof(Callable_14136E2A0<F>) <= sizeof(*this))
            pWhere = this;
        else
            pWhere = AllocPayload_14007FF80(sizeof(Callable_14136E2A0<F>));
        if (pWhere != this)
            nValue = (unsigned long long)pWhere | 1;
        Storage tStorage(pWhere, this);
        new (tStorage.pWhere) Callable_14136E2A0<F>(tFunction);
        tStorage.Release();
    }
    __forceinline ~Payload_1412F4B00() { Clear(); }
    __forceinline void Swap(Payload_1412F4B00& other) { sub_0000000141095C00((PayloadSlot_141095C00*)this, (PayloadSlot_141095C00*)&other); }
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
    template <typename F> __forceinline Payload_1412F4B00& operator=(const F& f) { Payload_1412F4B00(f).Swap(*this); return *this; }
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
struct CallableBase_14136E2A0   // vtable 0x000000014162B7F8
{
    __forceinline CallableBase_14136E2A0() {}
    virtual void Destroy(int nFlags);   // 0x000000014005F160
    virtual void Invoke() = 0;
    virtual void GetInfo(PayloadInfo_14007FF80* pInfo) const = 0;
    virtual void MoveTo(void* pWhere) = 0;
    virtual void CopyTo(void* pWhere) const = 0;
};
// One function object behind that interface.
template <typename F> struct Callable_14136E2A0 : CallableBase_14136E2A0, F
{
    __forceinline Callable_14136E2A0(const F& other) : F(other) {}
    void Destroy(int nFlags) override;
    void Invoke() override;
    void GetInfo(PayloadInfo_14007FF80* pInfo) const override;
    void MoveTo(void* pWhere) override;
    void CopyTo(void* pWhere) const override;
};

// The captureless callbacks.
struct Fn30_14136E2A0 {};
struct Fn58_14136E2A0 {};
struct FnD0_14136E2A0 {};
struct FnF8_14136E2A0 {};

struct ITransport_14136E2A0;

// The function object a finished request calls: the caller's callback and the transport.
struct Handler_14136E2A0
{
    Payload_1412F4B00 tCallback;            // 0x00
    ITransport_14136E2A0* pTransport;       // 0x28

    __forceinline Handler_14136E2A0(const Payload_1412F4B00& other, ITransport_14136E2A0* p) : tCallback(other), pTransport(p) {}
    __forceinline Handler_14136E2A0(const Handler_14136E2A0& other) : tCallback(other.tCallback), pTransport(other.pTransport) {}
};

template <> void Callable_14136E2A0<Fn30_14136E2A0>::Destroy(int nFlags);   // 0x000000014005F160
template <> void Callable_14136E2A0<Fn30_14136E2A0>::Invoke();   // 0x000000014136F6D0
template <> void Callable_14136E2A0<Fn30_14136E2A0>::GetInfo(PayloadInfo_14007FF80* pInfo) const;   // 0x0000000140066BF0
template <> void Callable_14136E2A0<Fn30_14136E2A0>::MoveTo(void* pWhere);   // 0x000000014136F6C0
template <> void Callable_14136E2A0<Fn30_14136E2A0>::CopyTo(void* pWhere) const;   // 0x000000014136F6C0
template <> void Callable_14136E2A0<Fn58_14136E2A0>::Destroy(int nFlags);   // 0x000000014005F160
template <> void Callable_14136E2A0<Fn58_14136E2A0>::Invoke();   // 0x000000014136F720
template <> void Callable_14136E2A0<Fn58_14136E2A0>::GetInfo(PayloadInfo_14007FF80* pInfo) const;   // 0x0000000140066BF0
template <> void Callable_14136E2A0<Fn58_14136E2A0>::MoveTo(void* pWhere);   // 0x000000014136F710
template <> void Callable_14136E2A0<Fn58_14136E2A0>::CopyTo(void* pWhere) const;   // 0x000000014136F710
template <> void Callable_14136E2A0<Handler_14136E2A0>::Destroy(int nFlags);   // 0x000000014108C7C0
template <> void Callable_14136E2A0<Handler_14136E2A0>::Invoke();   // 0x00000001413258B0
template <> void Callable_14136E2A0<Handler_14136E2A0>::GetInfo(PayloadInfo_14007FF80* pInfo) const;   // 0x0000000140488EC0
template <> void Callable_14136E2A0<Handler_14136E2A0>::MoveTo(void* pWhere);   // 0x0000000141325850
template <> void Callable_14136E2A0<Handler_14136E2A0>::CopyTo(void* pWhere) const;   // 0x0000000141325850
template <> void Callable_14136E2A0<FnD0_14136E2A0>::Destroy(int nFlags);   // 0x000000014005F160
template <> void Callable_14136E2A0<FnD0_14136E2A0>::Invoke();   // 0x000000014136F9D0
template <> void Callable_14136E2A0<FnD0_14136E2A0>::GetInfo(PayloadInfo_14007FF80* pInfo) const;   // 0x0000000140066BF0
template <> void Callable_14136E2A0<FnD0_14136E2A0>::MoveTo(void* pWhere);   // 0x000000014136F9C0
template <> void Callable_14136E2A0<FnD0_14136E2A0>::CopyTo(void* pWhere) const;   // 0x000000014136F9C0
template <> void Callable_14136E2A0<FnF8_14136E2A0>::Destroy(int nFlags);   // 0x000000014005F160
template <> void Callable_14136E2A0<FnF8_14136E2A0>::Invoke();   // 0x000000014136F990
template <> void Callable_14136E2A0<FnF8_14136E2A0>::GetInfo(PayloadInfo_14007FF80* pInfo) const;   // 0x0000000140066BF0
template <> void Callable_14136E2A0<FnF8_14136E2A0>::MoveTo(void* pWhere);   // 0x000000014136F980
template <> void Callable_14136E2A0<FnF8_14136E2A0>::CopyTo(void* pWhere) const;   // 0x000000014136F980

__declspec(noreturn) void sub_000000014130A780(const char* szExpression, const char* szFile, int nLine);   // 0x000000014130A780
// iblis: differs its matched body ignores the three arguments every caller passes

struct Object_14136E2A0
{
    char unk0x00[0x30];
    Payload_1412F4B00 tCallback30;          // 0x30
    Payload_1412F4B00 tCallback58;          // 0x58
    Payload_1412F4B00 tCallback80;          // 0x80
    char unk0xa8[0x28];
    Payload_1412F4B00 tCallbackD0;          // 0xD0
    Payload_1412F4B00 tCallbackF8;          // 0xF8

    void Start(ITransport_14136E2A0* transport, Payload_1412F4B00& tCallback);
};

// Installs the request's callbacks: tCallback is what the answer goes to, over transport.
// 0x000000014136E2A0
void Object_14136E2A0::Start(ITransport_14136E2A0* transport, Payload_1412F4B00& tCallback)
{
    IPayload_14007FF80* callback = tCallback.Get();
    if (callback)
    {
        if (transport)
        {
            Handler_14136E2A0 tHandler(tCallback, transport);
            tCallback30 = Payload_1412F4B00(Fn30_14136E2A0());
            tCallback58 = Payload_1412F4B00(Fn58_14136E2A0());
            tCallback80 = tHandler;
            tCallbackD0 = FnD0_14136E2A0();
            tCallbackF8 = FnF8_14136E2A0();
            return;
        }
        sub_000000014130A780("ASSERT(transport)", "D:\\jenkins\\workspace\\diablo2_pipeline\\src\\lib\\Rpc\\include\\Rpc\\Transport.h", 0x14B);
    }
    sub_000000014130A780("ASSERT(callback)", "D:\\jenkins\\workspace\\diablo2_pipeline\\src\\lib\\Rpc\\include\\Rpc\\Transport.h", 0x14A);
}
