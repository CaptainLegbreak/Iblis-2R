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

unsigned long long* sub_00000001400660D0(unsigned long long* pTo, const unsigned long long* pFrom);   // 0x00000001400660D0

struct Payload_1412F4B00;
struct PayloadSlot_141095C00;
void sub_0000000141095C00(PayloadSlot_141095C00* pThis, PayloadSlot_141095C00* pOther);   // 0x0000000141095C00

template <typename F> struct Callable_1410778E0;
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
    __forceinline Payload_1412F4B00(Payload_1412F4B00&& other) { sub_00000001400660D0(&nValue, &other.nValue); }
    template <typename F> __forceinline Payload_1412F4B00(F tFunction)
    {
        nValue = 1;
        void* pWhere;
        if (sizeof(Callable_1410778E0<F>) <= sizeof(*this))
            pWhere = this;
        else
            pWhere = AllocPayload_14007FF80(sizeof(Callable_1410778E0<F>));
        if (pWhere != this)
            nValue = (unsigned long long)pWhere | 1;
        Storage tStorage(pWhere, this);
        new (tStorage.pWhere) Callable_1410778E0<F>(static_cast<F&&>(tFunction));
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
struct CallableBase_1410778E0   // vtable 0x000000014162B7F8
{
    __forceinline CallableBase_1410778E0() {}
    virtual void Destroy(int nFlags);   // 0x000000014005F160
    virtual void Invoke() = 0;
    virtual void GetInfo(PayloadInfo_14007FF80* pInfo) const = 0;
    virtual void MoveTo(void* pWhere) = 0;
    virtual void CopyTo(void* pWhere) const = 0;
};
// One function object behind that interface.
template <typename F> struct Callable_1410778E0 : CallableBase_1410778E0, F
{
    __forceinline Callable_1410778E0(F&& other) : F(static_cast<F&&>(other)) {}
    void Destroy(int nFlags) override;
    void Invoke() override;
    void GetInfo(PayloadInfo_14007FF80* pInfo) const override;
    void MoveTo(void* pWhere) override;
    void CopyTo(void* pWhere) const override;
};

union SmallObjectHolder;
// The request message.
struct IMessage_1411AAF90
{
    unsigned char aData[0x30];

    IMessage_1411AAF90(const IMessage_1411AAF90& other);   // 0x000000014112D450
    ~IMessage_1411AAF90();   // 0x000000014112D4B0
};
struct Client_1410778E0;
void sub_0000000141077240(void* pClient, const int* pValue, void* pUnused3, void* pMessage, SmallObjectHolder* pHolder);   // 0x0000000141077240

// std::bind(&handler, pClient, _1, _2, message, callback): the arguments are laid out last one first.
struct Placeholder_1410778E0 { __forceinline Placeholder_1410778E0() {} __forceinline Placeholder_1410778E0(const Placeholder_1410778E0&) {} };
struct Bound4_1410778E0
{
    Payload_1412F4B00 tCallback;
    __forceinline Bound4_1410778E0(const Payload_1412F4B00& t) : tCallback(t) {}
    __forceinline Bound4_1410778E0(Bound4_1410778E0&& o) : tCallback(static_cast<Payload_1412F4B00&&>(o.tCallback)) {}
};
struct Bound3_1410778E0 : Bound4_1410778E0
{
    IMessage_1411AAF90 tMessage;
    __forceinline Bound3_1410778E0(const IMessage_1411AAF90& m, const Payload_1412F4B00& t) : Bound4_1410778E0(t), tMessage(m) {}
    __forceinline Bound3_1410778E0(Bound3_1410778E0&& o) : Bound4_1410778E0(static_cast<Bound4_1410778E0&&>(o)), tMessage(o.tMessage) {}
};
struct Bound0_1410778E0 : Bound3_1410778E0
{
    alignas(8) Placeholder_1410778E0 tSecond;
    alignas(8) Placeholder_1410778E0 tFirst;
    Client_1410778E0* pClient;
    __forceinline Bound0_1410778E0(Client_1410778E0* const& p, const IMessage_1411AAF90& m, const Payload_1412F4B00& t) : Bound3_1410778E0(m, t), pClient(p) {}
    __forceinline Bound0_1410778E0(Bound0_1410778E0&& o) : Bound3_1410778E0(static_cast<Bound3_1410778E0&&>(o)), pClient(o.pClient) {}
};
struct Binder_1410778E0
{
    void (*pfn)(void*, const int*, void*, void*, SmallObjectHolder*);
    Bound0_1410778E0 tBound;
    __forceinline Binder_1410778E0(void (*p)(void*, const int*, void*, void*, SmallObjectHolder*), Client_1410778E0* const& pClient, const IMessage_1411AAF90& m, const Payload_1412F4B00& t) : pfn(p), tBound(pClient, m, t) {}
    __forceinline Binder_1410778E0(Binder_1410778E0&& o) : pfn(o.pfn), tBound(static_cast<Bound0_1410778E0&&>(o.tBound)) {}
};
template <> void Callable_1410778E0<Binder_1410778E0>::Destroy(int nFlags);   // 0x0000000141077DB0
template <> void Callable_1410778E0<Binder_1410778E0>::Invoke();   // 0x0000000141077830
template <> void Callable_1410778E0<Binder_1410778E0>::GetInfo(PayloadInfo_14007FF80* pInfo) const;   // 0x0000000140BF00B0
template <> void Callable_1410778E0<Binder_1410778E0>::MoveTo(void* pWhere);   // 0x0000000141077A90
template <> void Callable_1410778E0<Binder_1410778E0>::CopyTo(void* pWhere) const;   // 0x0000000141077AA0

struct Channel_1410778E0
{
    unsigned char pad00[0x08];
    unsigned int nService;                  // 0x08
};
struct Session_1410778E0
{
    unsigned char pad00[0x148];
    Channel_1410778E0* pChannel;                // 0x148
};
struct Connection_1410778E0
{
    unsigned char pad00[0xB8];
    Session_1410778E0* pSession;                // 0xB8
};
struct Client_1410778E0
{
    void* p00;                              // 0x00
    Connection_1410778E0* pConnection;          // 0x08
};
struct String_141186170;
void sub_00000001411AAF90(unsigned int nConnection, const String_141186170& sTarget, const IMessage_1411AAF90* pRequest, const Payload_1412F4B00& tCallback);   // 0x00000001411AAF90

// The deferred call: a client, its request and the callback that gets the answer.
struct Call_1410778E0
{
    void* pVtbl;                            // 0x00
    Client_1410778E0* pClient;                  // 0x08
    IMessage_1411AAF90 tMessage;                 // 0x10
    unsigned char aOptions[0x28];           // 0x40
    Payload_1412F4B00 tCallback;            // 0x68

    void Run();
};

// Sends the request over the client's connection; the answer goes to the bound handler.
// 0x00000001410778E0
void Call_1410778E0::Run()
{
    Payload_1412F4B00 tHandler(Binder_1410778E0(&sub_0000000141077240, pClient, tMessage, tCallback));
    sub_00000001411AAF90(pClient->pConnection->pSession->pChannel->nService, *(const String_141186170*)((String_141186170*)aOptions), (const IMessage_1411AAF90*)&tMessage, *(const Payload_1412F4B00*)(&tHandler));
}
