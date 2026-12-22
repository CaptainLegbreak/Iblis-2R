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
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

inline void* AllocPayload_14008F8C0(unsigned long long nSize)
{
    IAllocator_415AEB00* pAllocator = sub_0000000140BB4BD0();
    void* (*pfnAlloc)(IAllocator_415AEB00*, unsigned long long, unsigned long long) = (void* (*)(IAllocator_415AEB00*, unsigned long long, unsigned long long))pAllocator->pVtbl->pSlots[1];
    return pfnAlloc(pAllocator, nSize, 16);
}

struct Payload_1413832F0;
struct PayloadSlot_14111A250;
void sub_000000014111A250(PayloadSlot_14111A250* pThis, PayloadSlot_14111A250* pOther);   // 0x000000014111A250

template <typename F> struct Callable_1413FD0A0;
struct Payload_1413832F0
{
    unsigned long long nValue;
    char aStorage[32];

    __forceinline Payload_1413832F0() { nValue = 1; }
    Payload_1413832F0(const Payload_1413832F0& other);   // 0x000000014008D6F0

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
                IAllocator_415AEB00* pAllocator = sub_0000000140BB4BD0();
                pAllocator->pVtbl->Free(pAllocator, pWhere);
            }
        }
        __forceinline void Release() { pWhere = nullptr; }
    };
    template <typename F> __forceinline Payload_1413832F0(F tFunction)
    {
        nValue = 1;
        void* pWhere;
        if (sizeof(Callable_1413FD0A0<F>) <= sizeof(*this))
            pWhere = this;
        else
            pWhere = AllocPayload_14008F8C0(sizeof(Callable_1413FD0A0<F>));
        if (pWhere != this)
            nValue = (unsigned long long)pWhere | 1;
        Storage tStorage(pWhere, this);
        new (tStorage.pWhere) Callable_1413FD0A0<F>(tFunction);
        tStorage.Release();
    }
    __forceinline ~Payload_1413832F0() { Clear(); }
    __forceinline void Swap(Payload_1413832F0& other) { sub_000000014111A250((PayloadSlot_14111A250*)this, (PayloadSlot_14111A250*)&other); }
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
    template <typename F> __forceinline Payload_1413832F0& operator=(const F& f) { Payload_1413832F0(f).Swap(*this); return *this; }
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
struct CallableBase_1413FD0A0   // vtable 0x0000000141717548
{
    __forceinline CallableBase_1413FD0A0() {}
    virtual void Destroy(int nFlags);   // 0x000000014005F380
    virtual void Invoke() = 0;
    virtual void GetInfo(PayloadInfo_14008F8C0* pInfo) const = 0;
    virtual void MoveTo(void* pWhere) = 0;
    virtual void CopyTo(void* pWhere) const = 0;
};
// One function object behind that interface.
template <typename F> struct Callable_1413FD0A0 : CallableBase_1413FD0A0, F
{
    __forceinline Callable_1413FD0A0(const F& other) : F(other) {}
    void Destroy(int nFlags) override;
    void Invoke() override;
    void GetInfo(PayloadInfo_14008F8C0* pInfo) const override;
    void MoveTo(void* pWhere) override;
    void CopyTo(void* pWhere) const override;
};

// The captureless callbacks.
struct Fn30_1413FD0A0 {};
struct Fn58_1413FD0A0 {};
struct FnD0_1413FD0A0 {};
struct FnF8_1413FD0A0 {};

struct ITransport_1413FD0A0;

// The function object a finished request calls: the caller's callback and the transport.
struct Handler_1413FD0A0
{
    Payload_1413832F0 tCallback;            // 0x00
    ITransport_1413FD0A0* pTransport;       // 0x28

    __forceinline Handler_1413FD0A0(const Payload_1413832F0& other, ITransport_1413FD0A0* p) : tCallback(other), pTransport(p) {}
    __forceinline Handler_1413FD0A0(const Handler_1413FD0A0& other) : tCallback(other.tCallback), pTransport(other.pTransport) {}
};

template <> void Callable_1413FD0A0<Fn30_1413FD0A0>::Destroy(int nFlags);   // 0x000000014005F380
template <> void Callable_1413FD0A0<Fn30_1413FD0A0>::Invoke();   // 0x00000001413FE4D0
template <> void Callable_1413FD0A0<Fn30_1413FD0A0>::GetInfo(PayloadInfo_14008F8C0* pInfo) const;   // 0x000000014006C580
template <> void Callable_1413FD0A0<Fn30_1413FD0A0>::MoveTo(void* pWhere);   // 0x00000001413FE4C0
template <> void Callable_1413FD0A0<Fn30_1413FD0A0>::CopyTo(void* pWhere) const;   // 0x00000001413FE4C0
template <> void Callable_1413FD0A0<Fn58_1413FD0A0>::Destroy(int nFlags);   // 0x000000014005F380
template <> void Callable_1413FD0A0<Fn58_1413FD0A0>::Invoke();   // 0x00000001413FE520
template <> void Callable_1413FD0A0<Fn58_1413FD0A0>::GetInfo(PayloadInfo_14008F8C0* pInfo) const;   // 0x000000014006C580
template <> void Callable_1413FD0A0<Fn58_1413FD0A0>::MoveTo(void* pWhere);   // 0x00000001413FE510
template <> void Callable_1413FD0A0<Fn58_1413FD0A0>::CopyTo(void* pWhere) const;   // 0x00000001413FE510
template <> void Callable_1413FD0A0<Handler_1413FD0A0>::Destroy(int nFlags);   // 0x0000000141110BA0
template <> void Callable_1413FD0A0<Handler_1413FD0A0>::Invoke();   // 0x00000001413B3C20
template <> void Callable_1413FD0A0<Handler_1413FD0A0>::GetInfo(PayloadInfo_14008F8C0* pInfo) const;   // 0x00000001404D55E0
template <> void Callable_1413FD0A0<Handler_1413FD0A0>::MoveTo(void* pWhere);   // 0x00000001413B3BC0
template <> void Callable_1413FD0A0<Handler_1413FD0A0>::CopyTo(void* pWhere) const;   // 0x00000001413B3BC0
template <> void Callable_1413FD0A0<FnD0_1413FD0A0>::Destroy(int nFlags);   // 0x000000014005F380
template <> void Callable_1413FD0A0<FnD0_1413FD0A0>::Invoke();   // 0x00000001413FE7D0
template <> void Callable_1413FD0A0<FnD0_1413FD0A0>::GetInfo(PayloadInfo_14008F8C0* pInfo) const;   // 0x000000014006C580
template <> void Callable_1413FD0A0<FnD0_1413FD0A0>::MoveTo(void* pWhere);   // 0x00000001413FE7C0
template <> void Callable_1413FD0A0<FnD0_1413FD0A0>::CopyTo(void* pWhere) const;   // 0x00000001413FE7C0
template <> void Callable_1413FD0A0<FnF8_1413FD0A0>::Destroy(int nFlags);   // 0x000000014005F380
template <> void Callable_1413FD0A0<FnF8_1413FD0A0>::Invoke();   // 0x00000001413FE790
template <> void Callable_1413FD0A0<FnF8_1413FD0A0>::GetInfo(PayloadInfo_14008F8C0* pInfo) const;   // 0x000000014006C580
template <> void Callable_1413FD0A0<FnF8_1413FD0A0>::MoveTo(void* pWhere);   // 0x00000001413FE780
template <> void Callable_1413FD0A0<FnF8_1413FD0A0>::CopyTo(void* pWhere) const;   // 0x00000001413FE780

__declspec(noreturn) void sub_00000001413995E0(const char* szExpression, const char* szFile, int nLine);   // 0x00000001413995E0
// iblis: differs its matched body ignores the three arguments every caller passes

struct Object_1413FD0A0
{
    char unk0x00[0x30];
    Payload_1413832F0 tCallback30;          // 0x30
    Payload_1413832F0 tCallback58;          // 0x58
    Payload_1413832F0 tCallback80;          // 0x80
    char unk0xa8[0x28];
    Payload_1413832F0 tCallbackD0;          // 0xD0
    Payload_1413832F0 tCallbackF8;          // 0xF8

    void Start(ITransport_1413FD0A0* transport, Payload_1413832F0& tCallback);
};

// Installs the request's callbacks: tCallback is what the answer goes to, over transport.
// 0x00000001413FD0A0
void Object_1413FD0A0::Start(ITransport_1413FD0A0* transport, Payload_1413832F0& tCallback)
{
    IPayload_14008F8C0* callback = tCallback.Get();
    if (callback)
    {
        if (transport)
        {
            Handler_1413FD0A0 tHandler(tCallback, transport);
            tCallback30 = Payload_1413832F0(Fn30_1413FD0A0());
            tCallback58 = Payload_1413832F0(Fn58_1413FD0A0());
            tCallback80 = tHandler;
            tCallbackD0 = FnD0_1413FD0A0();
            tCallbackF8 = FnF8_1413FD0A0();
            return;
        }
        sub_00000001413995E0("ASSERT(transport)", "D:\\jenkins\\workspace\\diablo2_pipeline\\src\\lib\\Rpc\\include\\Rpc\\Transport.h", 0x14B);
    }
    sub_00000001413995E0("ASSERT(callback)", "D:\\jenkins\\workspace\\diablo2_pipeline\\src\\lib\\Rpc\\include\\Rpc\\Transport.h", 0x14A);
}
