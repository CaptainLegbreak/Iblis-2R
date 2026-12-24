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
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005EF70(Tagged14005F1C0* pTagged);   // 0x000000014005EF70
struct Storage_14006E5A0;
Storage_14006E5A0* sub_000000014006E5A0(Storage_14006E5A0* pTo, Storage_14006E5A0* pFrom);   // 0x000000014006E5A0
unsigned long long* sub_000000014007FF80(unsigned long long* pTo, const unsigned long long* pFrom);   // 0x000000014007FF80

struct Handler_14108FAC0
{
    virtual void Destroy(int nFlags);
};

struct Lambda_14108FAC0;
struct Payload_1412F4B00
{
    unsigned long long nTag;                // 0x00
    char aStorage[32];                      // 0x08: the inline object

    Payload_1412F4B00(Lambda_14108FAC0&& t);
    Payload_1412F4B00(const Payload_1412F4B00& tOther)
    {
        nTag = 1;
        sub_000000014006E5A0((Storage_14006E5A0*)this, (Storage_14006E5A0*)&tOther);
    }
    Payload_1412F4B00(Payload_1412F4B00&& tOther)
    {
        nTag = 1;
        sub_000000014007FF80(&nTag, &tOther.nTag);
    }
    __forceinline ~Payload_1412F4B00()
    {
        Handler_14108FAC0* p = (*(const unsigned char*)&nTag & 1) ? (Handler_14108FAC0*)(nTag & ~1ULL) : (Handler_14108FAC0*)this;
        if (p)
        {
            p->Destroy(0);
            sub_000000014005EF70((Tagged14005F1C0*)this);
        }
    }
};

struct Requester_14108FAC0;
struct Lambda_14108FAC0
{
    Requester_14108FAC0* pThis;             // 0x00
    Payload_1412F4B00 tReply;              // 0x08
};

extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_00000001416D2550[];   // 0x00000001416D2550

struct CallableBase_14108FAC0
{
    void** pVtbl;                           // 0x00

    CallableBase_14108FAC0() : pVtbl(g_000000014162B7F8) {}
};

struct Callable_14108FAC0 : CallableBase_14108FAC0
{
    Lambda_14108FAC0 tLambda;               // 0x08

    Callable_14108FAC0(Lambda_14108FAC0&& t) : tLambda(static_cast<Lambda_14108FAC0&&>(t))
    {
        pVtbl = g_00000001416D2550;
    }
};

inline Payload_1412F4B00::Payload_1412F4B00(Lambda_14108FAC0&& t)
{
    nTag = 1;
    IAllocator_415AEB00* pAllocator = sub_0000000140B3AC60();
    void* (*pfnAlloc)(IAllocator_415AEB00*, unsigned long long, unsigned long long) =
        (void* (*)(IAllocator_415AEB00*, unsigned long long, unsigned long long))(*(void***)pAllocator)[1];
    void* pMemory = pfnAlloc(pAllocator, sizeof(Callable_14108FAC0), 16);
    if (pMemory != this)
        nTag = (unsigned long long)pMemory | 1;
    new (pMemory) Callable_14108FAC0(static_cast<Lambda_14108FAC0&&>(t));
}

extern const char g_00000001416F6DC0[];   // 0x00000001416F6DC0
extern const char g_000000014167F0C8[];   // 0x000000014167F0C8
void sub_0000000140A02FE0(void* pMember);   // 0x0000000140A02FE0

struct Base_140065DC0
{
    const void* pVtbl;
    Base_140065DC0(const void* p) : pVtbl(p) {}
    ~Base_140065DC0() { pVtbl = g_000000014167F0C8; }
};

struct Metadata_140065DC0
{
    void* pData;                            // 0x08
    Metadata_140065DC0() : pData(nullptr) {}
    ~Metadata_140065DC0() { sub_0000000140A02FE0(this); }
};

// The request message: a has-bit and one pointer field.
struct IMessage_1411C4A50 : Base_140065DC0
{
    Metadata_140065DC0 tMetadata;           // 0x08
    unsigned int aHasBits[1];               // 0x10
    int nCachedSize;                        // 0x14
    void* pValue;                           // 0x18

    IMessage_1411C4A50(void* p) : Base_140065DC0(g_00000001416F6DC0)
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
    ~IMessage_1411C4A50() { pVtbl = g_00000001416F6DC0; }
};

struct Context_14108FAC0
{
    char pad000[0x148];
    struct Id_14108FAC0* pId;               // 0x148
};
struct Id_14108FAC0
{
    char pad00[0x08];
    unsigned int nId;                       // 0x08
};
struct Owner_14108FAC0
{
    char pad000[0xB8];
    Context_14108FAC0* pContext;            // 0xB8
    char tChannel[8];                       // 0xC0
};

struct String_141186170;
void sub_00000001411C4A50(unsigned int nConnection, const String_141186170& sTarget, const IMessage_1411C4A50* pRequest, const Payload_1412F4B00& tCallback);   // 0x00000001411C4A50

struct Requester_14108FAC0
{
    char pad00[0x08];
    Owner_14108FAC0* pOwner;                // 0x08

    void Send(Payload_1412F4B00 tReply, void* pValue);
};

// 0x000000014108FAC0
void Requester_14108FAC0::Send(Payload_1412F4B00 tReply, void* pValue)
{
    IMessage_1411C4A50 tRequest(pValue);
    Payload_1412F4B00 tCallable(Lambda_14108FAC0{ this, tReply });
    sub_00000001411C4A50(pOwner->pContext->pId->nId, *(const String_141186170*)pOwner->tChannel, (const IMessage_1411C4A50*)&tRequest, *(const Payload_1412F4B00*)(&tCallable));
}
