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

unsigned long long* sub_000000014006B8F0(unsigned long long* pTo, const unsigned long long* pFrom);   // 0x000000014006B8F0

struct Payload_1413832F0;
struct PayloadSlot_14111A250;
void sub_000000014111A250(PayloadSlot_14111A250* pThis, PayloadSlot_14111A250* pOther);   // 0x000000014111A250

template <typename F> struct Callable_1410FB7A0;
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
    __forceinline Payload_1413832F0(Payload_1413832F0&& other) { sub_000000014006B8F0(&nValue, &other.nValue); }
    template <typename F> __forceinline Payload_1413832F0(F tFunction)
    {
        nValue = 1;
        void* pWhere;
        if (sizeof(Callable_1410FB7A0<F>) <= sizeof(*this))
            pWhere = this;
        else
            pWhere = AllocPayload_14008F8C0(sizeof(Callable_1410FB7A0<F>));
        if (pWhere != this)
            nValue = (unsigned long long)pWhere | 1;
        Storage tStorage(pWhere, this);
        new (tStorage.pWhere) Callable_1410FB7A0<F>(static_cast<F&&>(tFunction));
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
struct CallableBase_1410FB7A0   // vtable 0x0000000141717548
{
    __forceinline CallableBase_1410FB7A0() {}
    virtual void Destroy(int nFlags);   // 0x000000014005F380
    virtual void Invoke() = 0;
    virtual void GetInfo(PayloadInfo_14008F8C0* pInfo) const = 0;
    virtual void MoveTo(void* pWhere) = 0;
    virtual void CopyTo(void* pWhere) const = 0;
};
// One function object behind that interface.
template <typename F> struct Callable_1410FB7A0 : CallableBase_1410FB7A0, F
{
    __forceinline Callable_1410FB7A0(F&& other) : F(static_cast<F&&>(other)) {}
    void Destroy(int nFlags) override;
    void Invoke() override;
    void GetInfo(PayloadInfo_14008F8C0* pInfo) const override;
    void MoveTo(void* pWhere) override;
    void CopyTo(void* pWhere) const override;
};

union SmallObjectHolder;
// The request message.
struct IMessage_1412302B0
{
    unsigned char aData[0x38];

    IMessage_1412302B0(const IMessage_1412302B0& other);   // 0x00000001411B3370
    ~IMessage_1412302B0();   // 0x00000001411B33E0
};
struct Client_1410FB7A0;
void sub_00000001410FB6E0(void* pClient, const int* pValue, void* pUnused3, void* pMessage, SmallObjectHolder* pHolder);   // 0x00000001410FB6E0

// std::bind(&handler, pClient, _1, _2, message, callback): the arguments are laid out last one first.
struct Placeholder_1410FB7A0 { __forceinline Placeholder_1410FB7A0() {} __forceinline Placeholder_1410FB7A0(const Placeholder_1410FB7A0&) {} };
struct Bound4_1410FB7A0
{
    Payload_1413832F0 tCallback;
    __forceinline Bound4_1410FB7A0(const Payload_1413832F0& t) : tCallback(t) {}
    __forceinline Bound4_1410FB7A0(Bound4_1410FB7A0&& o) : tCallback(static_cast<Payload_1413832F0&&>(o.tCallback)) {}
};
struct Bound3_1410FB7A0 : Bound4_1410FB7A0
{
    IMessage_1412302B0 tMessage;
    __forceinline Bound3_1410FB7A0(const IMessage_1412302B0& m, const Payload_1413832F0& t) : Bound4_1410FB7A0(t), tMessage(m) {}
    __forceinline Bound3_1410FB7A0(Bound3_1410FB7A0&& o) : Bound4_1410FB7A0(static_cast<Bound4_1410FB7A0&&>(o)), tMessage(o.tMessage) {}
};
struct Bound0_1410FB7A0 : Bound3_1410FB7A0
{
    alignas(8) Placeholder_1410FB7A0 tSecond;
    alignas(8) Placeholder_1410FB7A0 tFirst;
    Client_1410FB7A0* pClient;
    __forceinline Bound0_1410FB7A0(Client_1410FB7A0* const& p, const IMessage_1412302B0& m, const Payload_1413832F0& t) : Bound3_1410FB7A0(m, t), pClient(p) {}
    __forceinline Bound0_1410FB7A0(Bound0_1410FB7A0&& o) : Bound3_1410FB7A0(static_cast<Bound3_1410FB7A0&&>(o)), pClient(o.pClient) {}
};
struct Binder_1410FB7A0
{
    void (*pfn)(void*, const int*, void*, void*, SmallObjectHolder*);
    Bound0_1410FB7A0 tBound;
    __forceinline Binder_1410FB7A0(void (*p)(void*, const int*, void*, void*, SmallObjectHolder*), Client_1410FB7A0* const& pClient, const IMessage_1412302B0& m, const Payload_1413832F0& t) : pfn(p), tBound(pClient, m, t) {}
    __forceinline Binder_1410FB7A0(Binder_1410FB7A0&& o) : pfn(o.pfn), tBound(static_cast<Bound0_1410FB7A0&&>(o.tBound)) {}
};
template <> void Callable_1410FB7A0<Binder_1410FB7A0>::Destroy(int nFlags);   // 0x00000001410FC470
template <> void Callable_1410FB7A0<Binder_1410FB7A0>::Invoke();   // 0x00000001410FB9D0
template <> void Callable_1410FB7A0<Binder_1410FB7A0>::GetInfo(PayloadInfo_14008F8C0* pInfo) const;   // 0x00000001410ECF20
template <> void Callable_1410FB7A0<Binder_1410FB7A0>::MoveTo(void* pWhere);   // 0x00000001410FB950
template <> void Callable_1410FB7A0<Binder_1410FB7A0>::CopyTo(void* pWhere) const;   // 0x00000001410FB960

struct Channel_1410FB7A0
{
    unsigned char pad00[0x08];
    unsigned int nService;                  // 0x08
};
struct Session_1410FB7A0
{
    unsigned char pad00[0x148];
    Channel_1410FB7A0* pChannel;                // 0x148
};
struct Connection_1410FB7A0
{
    unsigned char pad00[0xB8];
    Session_1410FB7A0* pSession;                // 0xB8
};
struct Client_1410FB7A0
{
    void* p00;                              // 0x00
    Connection_1410FB7A0* pConnection;          // 0x08
};
struct String_14120A9B0;
void sub_00000001412302B0(unsigned int nConnection, const String_14120A9B0& sTarget, const IMessage_1412302B0* pRequest, const Payload_1413832F0& tCallback);   // 0x00000001412302B0

// The deferred call: a client, its request and the callback that gets the answer.
struct Call_1410FB7A0
{
    void* pVtbl;                            // 0x00
    Client_1410FB7A0* pClient;                  // 0x08
    IMessage_1412302B0 tMessage;                 // 0x10
    unsigned char aOptions[0x28];           // 0x48
    Payload_1413832F0 tCallback;            // 0x70

    void Run();
};

// Sends the request over the client's connection; the answer goes to the bound handler.
// 0x00000001410FB7A0
void Call_1410FB7A0::Run()
{
    Payload_1413832F0 tHandler(Binder_1410FB7A0(&sub_00000001410FB6E0, pClient, tMessage, tCallback));
    sub_00000001412302B0(pClient->pConnection->pSession->pChannel->nService, *(const String_14120A9B0*)((String_14120A9B0*)aOptions), (const IMessage_1412302B0*)&tMessage, *(const Payload_1413832F0*)(&tHandler));
}
