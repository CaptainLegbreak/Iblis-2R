// Sends a request through the owner's channel: a small message on the stack (its has-bit and pointer set only when
// pValue is given) and the reply callable, wrapped with this object into a new callable.
#include <new>

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005F1C0(Tagged14005F1C0* pTagged);   // 0x000000014005F1C0
struct Storage_1400781C0;
Storage_1400781C0* sub_00000001400781C0(Storage_1400781C0* pTo, Storage_1400781C0* pFrom);   // 0x00000001400781C0
unsigned long long* sub_000000014008F8C0(unsigned long long* pTo, const unsigned long long* pFrom);   // 0x000000014008F8C0

struct Handler_141113EF0
{
    virtual void Destroy(int nFlags);
};

struct Lambda_141113EF0;
struct Payload_1413832F0
{
    unsigned long long nTag;                // 0x00
    char aStorage[32];                      // 0x08: the inline object

    Payload_1413832F0(Lambda_141113EF0&& t);
    Payload_1413832F0(const Payload_1413832F0& tOther)
    {
        nTag = 1;
        sub_00000001400781C0((Storage_1400781C0*)this, (Storage_1400781C0*)&tOther);
    }
    Payload_1413832F0(Payload_1413832F0&& tOther)
    {
        nTag = 1;
        sub_000000014008F8C0(&nTag, &tOther.nTag);
    }
    __forceinline ~Payload_1413832F0()
    {
        Handler_141113EF0* p = (*(const unsigned char*)&nTag & 1) ? (Handler_141113EF0*)(nTag & ~1ULL) : (Handler_141113EF0*)this;
        if (p)
        {
            p->Destroy(0);
            sub_000000014005F1C0((Tagged14005F1C0*)this);
        }
    }
};

struct Requester_141113EF0;
struct Lambda_141113EF0
{
    Requester_141113EF0* pThis;             // 0x00
    Payload_1413832F0 tReply;              // 0x08
};

extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_00000001417BFA70[];   // 0x00000001417BFA70

struct CallableBase_141113EF0
{
    void** pVtbl;                           // 0x00

    CallableBase_141113EF0() : pVtbl(g_0000000141717548) {}
};

struct Callable_141113EF0 : CallableBase_141113EF0
{
    Lambda_141113EF0 tLambda;               // 0x08

    Callable_141113EF0(Lambda_141113EF0&& t) : tLambda(static_cast<Lambda_141113EF0&&>(t))
    {
        pVtbl = g_00000001417BFA70;
    }
};

inline Payload_1413832F0::Payload_1413832F0(Lambda_141113EF0&& t)
{
    nTag = 1;
    IAllocator_415AEB00* pAllocator = sub_0000000140BB4BD0();
    void* (*pfnAlloc)(IAllocator_415AEB00*, unsigned long long, unsigned long long) =
        (void* (*)(IAllocator_415AEB00*, unsigned long long, unsigned long long))(*(void***)pAllocator)[1];
    void* pMemory = pfnAlloc(pAllocator, sizeof(Callable_141113EF0), 16);
    if (pMemory != this)
        nTag = (unsigned long long)pMemory | 1;
    new (pMemory) Callable_141113EF0(static_cast<Lambda_141113EF0&&>(t));
}

extern const char g_00000001417E4368[];   // 0x00000001417E4368
extern const char g_000000014176C5F0[];   // 0x000000014176C5F0
void sub_0000000140A7CCF0(void* pMember);   // 0x0000000140A7CCF0

struct Base_14006B5E0
{
    const void* pVtbl;
    Base_14006B5E0(const void* p) : pVtbl(p) {}
    ~Base_14006B5E0() { pVtbl = g_000000014176C5F0; }
};

struct Metadata_14006B5E0
{
    void* pData;                            // 0x08
    Metadata_14006B5E0() : pData(nullptr) {}
    ~Metadata_14006B5E0() { sub_0000000140A7CCF0(this); }
};

// The request message: a has-bit and one pointer field.
struct IMessage_1412493F0 : Base_14006B5E0
{
    Metadata_14006B5E0 tMetadata;           // 0x08
    unsigned int aHasBits[1];               // 0x10
    int nCachedSize;                        // 0x14
    void* pValue;                           // 0x18

    IMessage_1412493F0(void* p) : Base_14006B5E0(g_00000001417E4368)
    {
        aHasBits[0] = 0;
        nCachedSize = 0;
        pValue = nullptr;
        if (p)
        {
            aHasBits[0] = 1;
            pValue = p;
        }
    }
    ~IMessage_1412493F0() { pVtbl = g_00000001417E4368; }
};

struct Context_141113EF0
{
    char pad000[0x148];
    struct Id_141113EF0* pId;               // 0x148
};
struct Id_141113EF0
{
    char pad00[0x08];
    unsigned int nId;                       // 0x08
};
struct Owner_141113EF0
{
    char pad000[0xB8];
    Context_141113EF0* pContext;            // 0xB8
    char tChannel[8];                       // 0xC0
};

struct String_14120A9B0;
void sub_00000001412493F0(unsigned int nConnection, const String_14120A9B0& sTarget, const IMessage_1412493F0* pRequest, const Payload_1413832F0& tCallback);   // 0x00000001412493F0

struct Requester_141113EF0
{
    char pad00[0x08];
    Owner_141113EF0* pOwner;                // 0x08

    void Send(Payload_1413832F0 tReply, void* pValue);
};

// 0x0000000141113EF0
void Requester_141113EF0::Send(Payload_1413832F0 tReply, void* pValue)
{
    IMessage_1412493F0 tRequest(pValue);
    Payload_1413832F0 tCallable(Lambda_141113EF0{ this, tReply });
    sub_00000001412493F0(pOwner->pContext->pId->nId, *(const String_14120A9B0*)pOwner->tChannel, (const IMessage_1412493F0*)&tRequest, *(const Payload_1413832F0*)(&tCallable));
}
