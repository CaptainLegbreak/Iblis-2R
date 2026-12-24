extern "C" void* memset(void*, int, unsigned long long);
#pragma intrinsic(memset)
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

template <typename F> struct Callable_141074F00;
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
        if (sizeof(Callable_141074F00<F>) <= sizeof(*this))
            pWhere = this;
        else
            pWhere = AllocPayload_14007FF80(sizeof(Callable_141074F00<F>));
        if (pWhere != this)
            nValue = (unsigned long long)pWhere | 1;
        Storage tStorage(pWhere, this);
        new (tStorage.pWhere) Callable_141074F00<F>(tFunction.pfn, tFunction);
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
struct CallableBase_141074F00   // vtable 0x000000014162B7F8
{
    __forceinline CallableBase_141074F00() {}
    virtual void Destroy(int nFlags);   // 0x000000014005F160
    virtual void Invoke() = 0;
    virtual void GetInfo(PayloadInfo_14007FF80* pInfo) const = 0;
    virtual void MoveTo(void* pWhere) = 0;
    virtual void CopyTo(void* pWhere) const = 0;
};
// One function object behind that interface.
template <typename F> struct Callable_141074F00 : CallableBase_141074F00, F
{
    __forceinline Callable_141074F00(F&& other) : F(static_cast<F&&>(other)) {}
    // The handler goes by value: the original reads it before it stores the vtable.
    template <typename H> __forceinline Callable_141074F00(H p, F& other) : F(p, other) {}
    void Destroy(int nFlags) override;
    void Invoke() override;
    void GetInfo(PayloadInfo_14007FF80* pInfo) const override;
    void MoveTo(void* pWhere) override;
    void CopyTo(void* pWhere) const override;
};

union SmallObjectHolder;
void sub_0000000140A02FE0(void* pMember);   // 0x0000000140A02FE0
extern void* g_00000001416F4DA8[];   // 0x00000001416F4DA8

struct Metadata_141074F00
{
    void* pData;

    __forceinline Metadata_141074F00() : pData(nullptr) {}
    __forceinline ~Metadata_141074F00() { sub_0000000140A02FE0(this); }
};
// The empty message that goes out as the answer.
struct IMessage_1411AA130
{
    void** pVtbl;                           // 0x00
    Metadata_141074F00 tMetadata;            // 0x08
    unsigned int has_bits[1];               // 0x10
    int nCachedSize;                        // 0x10

    __forceinline IMessage_1411AA130() : pVtbl(g_00000001416F4DA8), tMetadata() { nCachedSize = 0; memset(has_bits, 0, sizeof(has_bits)); }
    __forceinline IMessage_1411AA130(const IMessage_1411AA130& from) : pVtbl(g_00000001416F4DA8), tMetadata() { nCachedSize = 0; memset(has_bits, 0, sizeof(has_bits)); MergeFrom(from); }
    __forceinline ~IMessage_1411AA130() { pVtbl = g_00000001416F4DA8; }
    void MergeFrom(const IMessage_1411AA130& from);   // 0x00000001411A7F80
};
struct Client_141074F00;
struct Response_1410750B0;
struct Owner_141074AA0
{
    void OnLoaded(const int& nResult, const Response_1410750B0& tResponse);   // 0x00000001410750B0
};

struct Placeholder_141074F00 { __forceinline Placeholder_141074F00() {} __forceinline Placeholder_141074F00(const Placeholder_141074F00&) {} };
// std::bind(&handler, pClient, _1, _2, message): the arguments are laid out last one first.
struct Bound3_141074F00
{
    IMessage_1411AA130 tMessage;
    __forceinline Bound3_141074F00(const IMessage_1411AA130& m) : tMessage(m) {}
    __forceinline Bound3_141074F00(Bound3_141074F00&& o) : tMessage(o.tMessage) {}
};
struct Bound0_141074F00 : Bound3_141074F00
{
    alignas(8) Placeholder_141074F00 tSecond;
    alignas(8) Placeholder_141074F00 tFirst;
    Client_141074F00* pClient;
    __forceinline Bound0_141074F00(Client_141074F00* const& p, const IMessage_1411AA130& m) : Bound3_141074F00(m), pClient(p) {}
    __forceinline Bound0_141074F00(Bound0_141074F00&& o) : Bound3_141074F00(static_cast<Bound3_141074F00&&>(o)), pClient(o.pClient) {}
};
typedef void (Owner_141074AA0::*Handler_141074F00)(const int&, const Response_1410750B0&);
struct Binder_141074F00
{
    Handler_141074F00 pfn;
    Bound0_141074F00 tBound;
    __forceinline Binder_141074F00(Handler_141074F00 p, Client_141074F00* const& pClient, const IMessage_1411AA130& m) : pfn(p), tBound(pClient, m) {}
    __forceinline Binder_141074F00(Binder_141074F00&& o) : pfn(o.pfn), tBound(static_cast<Bound0_141074F00&&>(o.tBound)) {}
    __forceinline Binder_141074F00(Handler_141074F00 p, Binder_141074F00& o) : pfn(p), tBound(static_cast<Bound0_141074F00&&>(o.tBound)) {}
};
template <> void Callable_141074F00<Binder_141074F00>::Destroy(int nFlags);   // 0x0000000141075BC0
template <> void Callable_141074F00<Binder_141074F00>::Invoke();   // 0x00000001410754A0
template <> void Callable_141074F00<Binder_141074F00>::GetInfo(PayloadInfo_14007FF80* pInfo) const;   // 0x000000014007E920
template <> void Callable_141074F00<Binder_141074F00>::MoveTo(void* pWhere);   // 0x0000000141075420
template <> void Callable_141074F00<Binder_141074F00>::CopyTo(void* pWhere) const;   // 0x0000000141075430

struct Message_00000001410F1350
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Clear();
    void MergeFrom(const Message_00000001410F1350& from);   // 0x00000001410F1350
    __forceinline void CopyFrom(const Message_00000001410F1350& from)
    {
        if (&from == this)
            return;
        Clear();
        MergeFrom(from);
    }

    void* internal_metadata;                // 0x08
    unsigned int has_bits[1];               // 0x10
    int nCachedSize;                        // 0x14
    int f_18;                               // 0x18
};
struct Header_141074F00
{
    unsigned char pad00[0x18];
    Message_00000001410F1350* pAddress;              // 0x18
};
extern void* Identity_default_instance_;   // 0x0000000141D20718
struct Text_141074F00
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08
};
struct String_1400357E0
{
    String_1400357E0& assign(const char* pText, unsigned long long nLength);   // 0x00000001400648B0
};

struct Channel_141074F00
{
    unsigned char pad00[0x08];
    unsigned int nService;                  // 0x08
};
struct Session_141074F00
{
    unsigned char pad00[0x148];
    Channel_141074F00* pChannel;                // 0x148
};
struct Connection_141074F00
{
    unsigned char pad00[0xB8];
    Session_141074F00* pSession;                // 0xB8
};
struct Client_141074F00
{
    void* p00;                              // 0x00
    Connection_141074F00* pConnection;          // 0x08
    unsigned char pad10[0x18];
    Message_00000001410F1350 tAddress;               // 0x28
    unsigned char aText[0x28];              // 0x48

    void Start(const Header_141074F00& tHeader, const Text_141074F00& tText);
};
struct String_141186170;
void sub_00000001411AA130(unsigned int nConnection, const String_141186170& sTarget, const IMessage_1411AA130* pRequest, const Payload_1412F4B00& tCallback);   // 0x00000001411AA130

// Takes over the address and the text, then sends an empty request over the client's connection; the answer goes to the bound handler.
// 0x0000000141074F00
void Client_141074F00::Start(const Header_141074F00& tHeader, const Text_141074F00& tText)
{
    tAddress.CopyFrom(tHeader.pAddress ? *tHeader.pAddress : *((Header_141074F00*)Identity_default_instance_)->pAddress);
    ((String_1400357E0*)aText)->assign(tText.pData, tText.nSize);
    IMessage_1411AA130 tMessage;
    Payload_1412F4B00 tHandler(Binder_141074F00(&Owner_141074AA0::OnLoaded, this, tMessage));
    sub_00000001411AA130(pConnection->pSession->pChannel->nService, *(const String_141186170*)aText, (const IMessage_1411AA130*)&tMessage, *(const Payload_1412F4B00*)(&tHandler));
}
