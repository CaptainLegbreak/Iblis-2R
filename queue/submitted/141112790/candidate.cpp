// Sends an empty request to the session's target; the answer goes to a function object holding the session, a copy
// of the request and the caller's function.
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

inline void* AllocPayload_14008F8C0(unsigned long long nSize)
{
    IAllocator_415AEB00* pAllocator = sub_0000000140BB4BD0();
    void* (*pfnAllocate)(IAllocator_415AEB00*, unsigned long long, unsigned long long) = (*(void* (***)(IAllocator_415AEB00*, unsigned long long, unsigned long long))pAllocator)[1];
    return pfnAllocate(pAllocator, nSize, 16);
}

struct Storage_1400781C0;
Storage_1400781C0* sub_00000001400781C0(Storage_1400781C0* pDest, Storage_1400781C0* pSource);   // 0x00000001400781C0
struct Payload_1413832F0;

template <typename F> struct Callable_141112790;
struct Payload_1413832F0
{
    unsigned long long nValue;
    char aStorage[32];

    __forceinline Payload_1413832F0() { nValue = 1; }
    __forceinline Payload_1413832F0(const Payload_1413832F0& other)
    {
        nValue = 1;
        sub_00000001400781C0((Storage_1400781C0*)this, (Storage_1400781C0*)&other);
    }
    __forceinline Payload_1413832F0(Payload_1413832F0&& other)
    {
        nValue = 1;
        sub_000000014008F8C0(&nValue, &other.nValue);
    }

    template <typename F> __forceinline Payload_1413832F0(F tFunction)
    {
        nValue = 1;
        void* pWhere;
        if (sizeof(Callable_141112790<F>) <= sizeof(*this))
            pWhere = this;
        else
            pWhere = AllocPayload_14008F8C0(sizeof(Callable_141112790<F>));
        if (pWhere != this)
            nValue = (unsigned long long)pWhere | 1;
        new (pWhere) Callable_141112790<F>(static_cast<F&&>(tFunction));
    }
    __forceinline ~Payload_1413832F0() { Clear(); }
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
};
extern "C" int __cdecl _purecall();   // 0x000000014156F44C
// iblis: differs the compiler declares it this way itself

// The interface of the function objects a payload holds.
struct CallableBase_141112790   // vtable 0x0000000141717548
{
    __forceinline CallableBase_141112790() {}
    virtual void Destroy(int nFlags);   // 0x000000014005F380
    virtual void Invoke() = 0;
    virtual void GetInfo(PayloadInfo_14008F8C0* pInfo) const = 0;
    virtual void MoveTo(void* pWhere) = 0;
    virtual void CopyTo(void* pWhere) const = 0;
};
// One function object behind that interface.
template <typename F> struct Callable_141112790 : CallableBase_141112790, F
{
    __forceinline Callable_141112790(F&& other) : F(static_cast<F&&>(other)) {}
    void Destroy(int nFlags) override;
    void Invoke() override;
    void GetInfo(PayloadInfo_14008F8C0* pInfo) const override;
    void MoveTo(void* pWhere) override;
    void CopyTo(void* pWhere) const override;
};

// The request as the handler holds it: the same layout, no array member.
extern void* g_00000001417E3F40[];     // 0x00000001417E3F40
extern const char g_000000014176C5F0[];     // 0x000000014176C5F0
void sub_0000000140A7CCF0(void* pMember);   // 0x0000000140A7CCF0
struct Message_000000014123D270
{
    const void* pVtbl;                      // 0x00
    void* pMetadata;                        // 0x08
    int nHasBits;                           // 0x10
    int nCachedSize;                        // 0x14

    __forceinline Message_000000014123D270(const Message_000000014123D270& from)
    {
        pMetadata = nullptr; pVtbl = g_00000001417E3F40; *(unsigned long long*)&nHasBits = 0;
        MergeFrom(from);
    }
    __forceinline Message_000000014123D270(Message_000000014123D270&& from) : pVtbl(g_00000001417E3F40)
    {
        pMetadata = nullptr; *(unsigned long long*)&nHasBits = 0;
        MergeFrom(from);
    }
    void MergeFrom(const Message_000000014123D270& from);   // 0x000000014123D270
};

struct Object_0000000141112940;
void sub_0000000141112940(Object_0000000141112940* pThis);   // 0x0000000141112940
struct Session_141112790;
// The caller's function as the handler keeps it: the same layout, no byte array.
struct KeptCallback_141112790
{
    unsigned long long nValue;              // 0x00
    void* pInline0;
    void* pInline1;
    void* pInline2;
    void* pInline3;

    __forceinline KeptCallback_141112790(const Payload_1413832F0& other) : nValue(1) { sub_00000001400781C0((Storage_1400781C0*)this, (Storage_1400781C0*)&other); }
    __forceinline KeptCallback_141112790(KeptCallback_141112790&& other) : nValue(1) { sub_000000014008F8C0(&nValue, &other.nValue); }
};
// What the answer needs: the session, the request and the caller's function.
struct Handler_141112790
{
    Session_141112790* pSession;            // 0x00
    Message_000000014123D270 tRequest;      // 0x08
    KeptCallback_141112790 tCallback;       // 0x20

    __forceinline Handler_141112790(Session_141112790* p, const Message_000000014123D270& tMessage, const Payload_1413832F0& t) : pSession(p), tRequest(tMessage), tCallback(t) {}
    __forceinline Handler_141112790(Handler_141112790&& other) : pSession(other.pSession), tRequest(static_cast<Message_000000014123D270&&>(other.tRequest)), tCallback(static_cast<KeptCallback_141112790&&>(other.tCallback)) {}
    ~Handler_141112790();
};
__forceinline Handler_141112790::~Handler_141112790() { sub_0000000141112940((Object_0000000141112940*)this); }
template <> void Callable_141112790<Handler_141112790>::Destroy(int nFlags);   // 0x000000014111DD70
template <> void Callable_141112790<Handler_141112790>::Invoke();   // 0x000000014111D440
template <> void Callable_141112790<Handler_141112790>::GetInfo(PayloadInfo_14008F8C0* pInfo) const;   // 0x0000000140A5C7A0
template <> void Callable_141112790<Handler_141112790>::MoveTo(void* pWhere);   // 0x000000014111D3C0
template <> void Callable_141112790<Handler_141112790>::CopyTo(void* pWhere) const;   // 0x000000014111D3D0

struct String_1412490D0;
struct IMessage_1412490D0;
void sub_00000001412490D0(unsigned int nConnection, const String_1412490D0& sTarget, const IMessage_1412490D0* pRequest, const Payload_1413832F0& tCallback);   // 0x00000001412490D0

struct Connection_141112790
{
    char p00[8];
    unsigned int nId;                       // 0x08
};
struct Network_141112790
{
    char p000[0x148];
    Connection_141112790* pConnection;      // 0x148
};
struct Owner_141112790
{
    char p00[0xB8];
    Network_141112790* pNetwork;            // 0xB8
    char tTarget[8];                        // 0xC0
};
struct Session_141112790
{
    void* p00;                              // 0x00
    Owner_141112790* pOwner;                // 0x08

    void sub_0000000141112790(Payload_1413832F0 tCallback);
};

// An empty protobuf request message.
struct Request_141112790
{
    const void* pVtbl;                      // 0x00
    void* pMetadata;                        // 0x08
    unsigned int aHasBits[1];               // 0x10
    int nCachedSize;                        // 0x14

    __forceinline Request_141112790() { pMetadata = nullptr; pVtbl = g_00000001417E3F40; *(unsigned long long*)aHasBits = 0; }
    __forceinline ~Request_141112790()
    {
        pVtbl = g_00000001417E3F40;
        sub_0000000140A7CCF0(&pMetadata);
        pVtbl = g_000000014176C5F0;
    }
};

// 0x0000000141112790
void Session_141112790::sub_0000000141112790(Payload_1413832F0 tCallback)
{
    Request_141112790 tRequest;
    sub_00000001412490D0(pOwner->pNetwork->pConnection->nId, (const String_1412490D0&)pOwner->tTarget, (const IMessage_1412490D0*)&tRequest,
        Payload_1413832F0(Handler_141112790(this, (const Message_000000014123D270&)tRequest, tCallback)));
}
