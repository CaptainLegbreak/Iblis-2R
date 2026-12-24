// Sends an empty request to the session's target; the answer goes to a function object holding the session, a copy
// of the request and the caller's function.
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

inline void* AllocPayload_14007FF80(unsigned long long nSize)
{
    IAllocator_415AEB00* pAllocator = sub_0000000140B3AC60();
    void* (*pfnAllocate)(IAllocator_415AEB00*, unsigned long long, unsigned long long) = (*(void* (***)(IAllocator_415AEB00*, unsigned long long, unsigned long long))pAllocator)[1];
    return pfnAllocate(pAllocator, nSize, 16);
}

struct Storage_14006E5A0;
Storage_14006E5A0* sub_000000014006E5A0(Storage_14006E5A0* pDest, Storage_14006E5A0* pSource);   // 0x000000014006E5A0
struct Payload_1412F4B00;

template <typename F> struct Callable_14108E3B0;
struct Payload_1412F4B00
{
    unsigned long long nValue;
    char aStorage[32];

    __forceinline Payload_1412F4B00() { nValue = 1; }
    __forceinline Payload_1412F4B00(const Payload_1412F4B00& other)
    {
        nValue = 1;
        sub_000000014006E5A0((Storage_14006E5A0*)this, (Storage_14006E5A0*)&other);
    }
    __forceinline Payload_1412F4B00(Payload_1412F4B00&& other)
    {
        nValue = 1;
        sub_000000014007FF80(&nValue, &other.nValue);
    }

    template <typename F> __forceinline Payload_1412F4B00(F tFunction)
    {
        nValue = 1;
        void* pWhere;
        if (sizeof(Callable_14108E3B0<F>) <= sizeof(*this))
            pWhere = this;
        else
            pWhere = AllocPayload_14007FF80(sizeof(Callable_14108E3B0<F>));
        if (pWhere != this)
            nValue = (unsigned long long)pWhere | 1;
        new (pWhere) Callable_14108E3B0<F>(static_cast<F&&>(tFunction));
    }
    __forceinline ~Payload_1412F4B00() { Clear(); }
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
};
extern "C" int __cdecl _purecall();   // 0x00000001414E0E0C
// iblis: differs the compiler declares it this way itself

// The interface of the function objects a payload holds.
struct CallableBase_14108E3B0   // vtable 0x000000014162B7F8
{
    __forceinline CallableBase_14108E3B0() {}
    virtual void Destroy(int nFlags);   // 0x000000014005F160
    virtual void Invoke() = 0;
    virtual void GetInfo(PayloadInfo_14007FF80* pInfo) const = 0;
    virtual void MoveTo(void* pWhere) = 0;
    virtual void CopyTo(void* pWhere) const = 0;
};
// One function object behind that interface.
template <typename F> struct Callable_14108E3B0 : CallableBase_14108E3B0, F
{
    __forceinline Callable_14108E3B0(F&& other) : F(static_cast<F&&>(other)) {}
    void Destroy(int nFlags) override;
    void Invoke() override;
    void GetInfo(PayloadInfo_14007FF80* pInfo) const override;
    void MoveTo(void* pWhere) override;
    void CopyTo(void* pWhere) const override;
};

// The request as the handler holds it: the same layout, no array member.
extern void* g_00000001416F6AC8[];     // 0x00000001416F6AC8
extern const char g_000000014167F0C8[];     // 0x000000014167F0C8
void sub_0000000140A02FE0(void* pMember);   // 0x0000000140A02FE0
struct Message_00000001411B8A00
{
    const void* pVtbl;                      // 0x00
    void* pMetadata;                        // 0x08
    int nHasBits;                           // 0x10
    int nCachedSize;                        // 0x14

    __forceinline Message_00000001411B8A00(const Message_00000001411B8A00& from)
    {
        pMetadata = nullptr; pVtbl = g_00000001416F6AC8; *(unsigned long long*)&nHasBits = 0;
        MergeFrom(from);
    }
    __forceinline Message_00000001411B8A00(Message_00000001411B8A00&& from) : pVtbl(g_00000001416F6AC8)
    {
        pMetadata = nullptr; *(unsigned long long*)&nHasBits = 0;
        MergeFrom(from);
    }
    void MergeFrom(const Message_00000001411B8A00& from);   // 0x00000001411B8A00
};

struct Object_000000014108E560;
void sub_000000014108E560(Object_000000014108E560* pThis);   // 0x000000014108E560
struct Session_14108E3B0;
// The caller's function as the handler keeps it: the same layout, no byte array.
struct KeptCallback_14108E3B0
{
    unsigned long long nValue;              // 0x00
    void* pInline0;
    void* pInline1;
    void* pInline2;
    void* pInline3;

    __forceinline KeptCallback_14108E3B0(const Payload_1412F4B00& other) : nValue(1) { sub_000000014006E5A0((Storage_14006E5A0*)this, (Storage_14006E5A0*)&other); }
    __forceinline KeptCallback_14108E3B0(KeptCallback_14108E3B0&& other) : nValue(1) { sub_000000014007FF80(&nValue, &other.nValue); }
};
// What the answer needs: the session, the request and the caller's function.
struct Handler_14108E3B0
{
    Session_14108E3B0* pSession;            // 0x00
    Message_00000001411B8A00 tRequest;      // 0x08
    KeptCallback_14108E3B0 tCallback;       // 0x20

    __forceinline Handler_14108E3B0(Session_14108E3B0* p, const Message_00000001411B8A00& tMessage, const Payload_1412F4B00& t) : pSession(p), tRequest(tMessage), tCallback(t) {}
    __forceinline Handler_14108E3B0(Handler_14108E3B0&& other) : pSession(other.pSession), tRequest(static_cast<Message_00000001411B8A00&&>(other.tRequest)), tCallback(static_cast<KeptCallback_14108E3B0&&>(other.tCallback)) {}
    ~Handler_14108E3B0();
};
__forceinline Handler_14108E3B0::~Handler_14108E3B0() { sub_000000014108E560((Object_000000014108E560*)this); }
template <> void Callable_14108E3B0<Handler_14108E3B0>::Destroy(int nFlags);   // 0x0000000141099640
template <> void Callable_14108E3B0<Handler_14108E3B0>::Invoke();   // 0x0000000141098D10
template <> void Callable_14108E3B0<Handler_14108E3B0>::GetInfo(PayloadInfo_14007FF80* pInfo) const;   // 0x00000001409E9AB0
template <> void Callable_14108E3B0<Handler_14108E3B0>::MoveTo(void* pWhere);   // 0x0000000141098C90
template <> void Callable_14108E3B0<Handler_14108E3B0>::CopyTo(void* pWhere) const;   // 0x0000000141098CA0

struct String_141186170;
struct IMessage_1411C4730;
void sub_00000001411C4730(unsigned int nConnection, const String_141186170& sTarget, const IMessage_1411C4730* pRequest, const Payload_1412F4B00& tCallback);   // 0x00000001411C4730

struct Connection_14108E3B0
{
    char p00[8];
    unsigned int nId;                       // 0x08
};
struct Network_14108E3B0
{
    char p000[0x148];
    Connection_14108E3B0* pConnection;      // 0x148
};
struct Owner_14108E3B0
{
    char p00[0xB8];
    Network_14108E3B0* pNetwork;            // 0xB8
    char tTarget[8];                        // 0xC0
};
struct Session_14108E3B0
{
    void* p00;                              // 0x00
    Owner_14108E3B0* pOwner;                // 0x08

    void sub_000000014108E3B0(Payload_1412F4B00 tCallback);
};

// An empty protobuf request message.
struct Request_14108E3B0
{
    const void* pVtbl;                      // 0x00
    void* pMetadata;                        // 0x08
    unsigned int aHasBits[1];               // 0x10
    int nCachedSize;                        // 0x14

    __forceinline Request_14108E3B0() { pMetadata = nullptr; pVtbl = g_00000001416F6AC8; *(unsigned long long*)aHasBits = 0; }
    __forceinline ~Request_14108E3B0()
    {
        pVtbl = g_00000001416F6AC8;
        sub_0000000140A02FE0(&pMetadata);
        pVtbl = g_000000014167F0C8;
    }
};

// 0x000000014108E3B0
void Session_14108E3B0::sub_000000014108E3B0(Payload_1412F4B00 tCallback)
{
    Request_14108E3B0 tRequest;
    sub_00000001411C4730(pOwner->pNetwork->pConnection->nId, (const String_141186170&)pOwner->tTarget, (const IMessage_1411C4730*)&tRequest, Payload_1412F4B00(Handler_14108E3B0(this, (const Message_00000001411B8A00&)tRequest, tCallback)));
}
