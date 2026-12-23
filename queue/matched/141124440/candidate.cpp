extern "C" void* memset(void*, int, unsigned long long);
#pragma intrinsic(memset)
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

template <typename F> struct Callable_141124440;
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
        if (sizeof(Callable_141124440<F>) <= sizeof(*this))
            pWhere = this;
        else
            pWhere = AllocPayload_14008F8C0(sizeof(Callable_141124440<F>));
        if (pWhere != this)
            nValue = (unsigned long long)pWhere | 1;
        Storage tStorage(pWhere, this);
        new (tStorage.pWhere) Callable_141124440<F>(tFunction.pfn, tFunction);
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
struct CallableBase_141124440   // vtable 0x0000000141717548
{
    __forceinline CallableBase_141124440() {}
    virtual void Destroy(int nFlags);   // 0x000000014005F380
    virtual void Invoke() = 0;
    virtual void GetInfo(PayloadInfo_14008F8C0* pInfo) const = 0;
    virtual void MoveTo(void* pWhere) = 0;
    virtual void CopyTo(void* pWhere) const = 0;
};
// One function object behind that interface.
template <typename F> struct Callable_141124440 : CallableBase_141124440, F
{
    __forceinline Callable_141124440(F&& other) : F(static_cast<F&&>(other)) {}
    // The handler goes by value: the original reads it before it stores the vtable.
    template <typename H> __forceinline Callable_141124440(H p, F& other) : F(p, other) {}
    void Destroy(int nFlags) override;
    void Invoke() override;
    void GetInfo(PayloadInfo_14008F8C0* pInfo) const override;
    void MoveTo(void* pWhere) override;
    void CopyTo(void* pWhere) const override;
};

union SmallObjectHolder;
void sub_0000000140A7CCF0(void* pMember);   // 0x0000000140A7CCF0
extern const char g_00000001417E88C0[];   // 0x00000001417E88C0
// iblis: differs it is a table of function pointers, used by address only

struct Metadata_141124440
{
    void* pData;

    __forceinline Metadata_141124440() : pData(nullptr) {}
    __forceinline ~Metadata_141124440() { sub_0000000140A7CCF0(this); }
};
// The empty message that goes out as the answer.
struct IMessage_141261B30
{
    void** pVtbl;                           // 0x00
    Metadata_141124440 tMetadata;            // 0x08
    unsigned int has_bits[1];               // 0x10
    int nCachedSize;                        // 0x10

    __forceinline IMessage_141261B30() : pVtbl((void**)g_00000001417E88C0), tMetadata() { nCachedSize = 0; memset(has_bits, 0, sizeof(has_bits)); }
    __forceinline IMessage_141261B30(const IMessage_141261B30& from) : pVtbl((void**)g_00000001417E88C0), tMetadata() { nCachedSize = 0; memset(has_bits, 0, sizeof(has_bits)); MergeFrom(from); }
    __forceinline ~IMessage_141261B30() { pVtbl = (void**)g_00000001417E88C0; }
    void MergeFrom(const IMessage_141261B30& from);   // 0x000000014125FA00
};
struct Client_141124440;
void sub_00000001411245F0(void* pClient, const int* pValue, void* pUnused3);   // 0x00000001411245F0

struct Placeholder_141124440 { __forceinline Placeholder_141124440() {} __forceinline Placeholder_141124440(const Placeholder_141124440&) {} };
// std::bind(&handler, pClient, _1, _2, message): the arguments are laid out last one first.
struct Bound3_141124440
{
    IMessage_141261B30 tMessage;
    __forceinline Bound3_141124440(const IMessage_141261B30& m) : tMessage(m) {}
    __forceinline Bound3_141124440(Bound3_141124440&& o) : tMessage(o.tMessage) {}
};
struct Bound0_141124440 : Bound3_141124440
{
    alignas(8) Placeholder_141124440 tSecond;
    alignas(8) Placeholder_141124440 tFirst;
    Client_141124440* pClient;
    __forceinline Bound0_141124440(Client_141124440* const& p, const IMessage_141261B30& m) : Bound3_141124440(m), pClient(p) {}
    __forceinline Bound0_141124440(Bound0_141124440&& o) : Bound3_141124440(static_cast<Bound3_141124440&&>(o)), pClient(o.pClient) {}
};
typedef void (*Handler_141124440)(void*, const int*, void*);
struct Binder_141124440
{
    Handler_141124440 pfn;
    Bound0_141124440 tBound;
    __forceinline Binder_141124440(Handler_141124440 p, Client_141124440* const& pClient, const IMessage_141261B30& m) : pfn(p), tBound(pClient, m) {}
    __forceinline Binder_141124440(Binder_141124440&& o) : pfn(o.pfn), tBound(static_cast<Bound0_141124440&&>(o.tBound)) {}
    __forceinline Binder_141124440(Handler_141124440 p, Binder_141124440& o) : pfn(p), tBound(static_cast<Bound0_141124440&&>(o.tBound)) {}
};
template <> void Callable_141124440<Binder_141124440>::Destroy(int nFlags);   // 0x00000001411255D0
template <> void Callable_141124440<Binder_141124440>::Invoke();   // 0x00000001410F9840
template <> void Callable_141124440<Binder_141124440>::GetInfo(PayloadInfo_14008F8C0* pInfo) const;   // 0x000000014008E3A0
template <> void Callable_141124440<Binder_141124440>::MoveTo(void* pWhere);   // 0x0000000141125170
template <> void Callable_141124440<Binder_141124440>::CopyTo(void* pWhere) const;   // 0x0000000141125180

struct Message_0000000141175800
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Clear();
    void MergeFrom(const Message_0000000141175800& from);   // 0x0000000141175800
    __forceinline void CopyFrom(const Message_0000000141175800& from)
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
struct Header_141124440
{
    unsigned char pad00[0x18];
    Message_0000000141175800* pAddress;              // 0x18
};
extern void* Identity_default_instance_;   // 0x0000000141E0F938
// iblis: differs the others only pass the pointer on; this one reads the address through it
struct Text_141124440
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08
};
void sub_0000000140069E00(void* pString, const char* pText, unsigned long long nLength);   // 0x0000000140069E00

struct Channel_141124440
{
    unsigned char pad00[0x08];
    unsigned int nService;                  // 0x08
};
struct Session_141124440
{
    unsigned char pad00[0x148];
    Channel_141124440* pChannel;                // 0x148
};
struct Connection_141124440
{
    unsigned char pad00[0xB8];
    Session_141124440* pSession;                // 0xB8
};
struct Client_141124440
{
    void* p00;                              // 0x00
    Connection_141124440* pConnection;          // 0x08
    unsigned char pad10[0x18];
    Message_0000000141175800 tAddress;               // 0x28
    unsigned char aText[0x28];              // 0x48

    void Start(const Header_141124440& tHeader, const Text_141124440& tText);
};
struct String_14120A9B0;
void sub_0000000141261B30(unsigned int nConnection, const String_14120A9B0& sTarget, const IMessage_141261B30* pRequest, const Payload_1413832F0& tCallback);   // 0x0000000141261B30

// Takes over the address and the text, then sends an empty request over the client's connection; the answer goes to the bound handler.
// 0x0000000141124440
void Client_141124440::Start(const Header_141124440& tHeader, const Text_141124440& tText)
{
    tAddress.CopyFrom(tHeader.pAddress ? *tHeader.pAddress : *((Header_141124440*)Identity_default_instance_)->pAddress);
    sub_0000000140069E00(aText, tText.pData, tText.nSize);
    IMessage_141261B30 tMessage;
    Payload_1413832F0 tHandler(Binder_141124440(&sub_00000001411245F0, this, tMessage));
    sub_0000000141261B30(pConnection->pSession->pChannel->nService, *(const String_14120A9B0*)aText, (const IMessage_141261B30*)&tMessage, *(const Payload_1413832F0*)(&tHandler));
}
