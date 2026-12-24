// Sends a request through the owner's channel: a small message on the stack (its has-bit and pointer set only when
// nValue is given) and the reply callable, wrapped with this object into a new callable.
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

struct Handler_14108F8F0
{
    virtual void Destroy(int nFlags);
};

struct Lambda_14108F8F0;
struct Payload_1412F4B00
{
    unsigned long long nTag;                // 0x00
    char aStorage[32];                      // 0x08: the inline object

    Payload_1412F4B00(Lambda_14108F8F0&& t);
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
        Handler_14108F8F0* p = (*(const unsigned char*)&nTag & 1) ? (Handler_14108F8F0*)(nTag & ~1ULL) : (Handler_14108F8F0*)this;
        if (p)
        {
            p->Destroy(0);
            sub_000000014005EF70((Tagged14005F1C0*)this);
        }
    }
};

struct Requester_14108F8F0;
struct Lambda_14108F8F0
{
    Requester_14108F8F0* pThis;             // 0x00
    Payload_1412F4B00 tReply;              // 0x08
};

extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_00000001416D1FD0[];   // 0x00000001416D1FD0

struct CallableBase_14108F8F0
{
    void** pVtbl;                           // 0x00

    CallableBase_14108F8F0() : pVtbl(g_000000014162B7F8) {}
};

struct Callable_14108F8F0 : CallableBase_14108F8F0
{
    Lambda_14108F8F0 tLambda;               // 0x08

    Callable_14108F8F0(Lambda_14108F8F0&& t) : tLambda(static_cast<Lambda_14108F8F0&&>(t))
    {
        pVtbl = g_00000001416D1FD0;
    }
};

inline Payload_1412F4B00::Payload_1412F4B00(Lambda_14108F8F0&& t)
{
    nTag = 1;
    IAllocator_415AEB00* pAllocator = sub_0000000140B3AC60();
    void* (*pfnAlloc)(IAllocator_415AEB00*, unsigned long long, unsigned long long) =
        (void* (*)(IAllocator_415AEB00*, unsigned long long, unsigned long long))(*(void***)pAllocator)[1];
    void* pMemory = pfnAlloc(pAllocator, sizeof(Callable_14108F8F0), 16);
    if (pMemory != this)
        nTag = (unsigned long long)pMemory | 1;
    new (pMemory) Callable_14108F8F0(static_cast<Lambda_14108F8F0&&>(t));
}

extern const char g_00000001416F6868[];   // 0x00000001416F6868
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

struct SubMessage_14108F8F0
{
    virtual ~SubMessage_14108F8F0();
};

// The request message: a has-bit, a sub-message and a 64-bit field.
struct IMessage_1411C5510 : Base_140065DC0
{
    static IMessage_1411C5510* default_instance_;   // 0x0000000141D20E78

    Metadata_140065DC0 tMetadata;           // 0x08
    unsigned int aHasBits[1];               // 0x10
    int nCachedSize;                        // 0x14
    SubMessage_14108F8F0* pHeader;          // 0x18
    unsigned long long nValue;              // 0x20

    IMessage_1411C5510(unsigned long long p) : Base_140065DC0(g_00000001416F6868)
    {
        aHasBits[0] = 0;
        nCachedSize = 0;
        pHeader = nullptr;
        nValue = 0;
        if (p)
        {
            aHasBits[0] = 2;
            nValue = p;
        }
    }
    ~IMessage_1411C5510()
    {
        pVtbl = g_00000001416F6868;
        if (this != default_instance_)
            delete pHeader;
    }
};

struct Context_14108F8F0
{
    char pad000[0x148];
    struct Id_14108F8F0* pId;               // 0x148
};
struct Id_14108F8F0
{
    char pad00[0x08];
    unsigned int nId;                       // 0x08
};
struct Owner_14108F8F0
{
    char pad000[0xB8];
    Context_14108F8F0* pContext;            // 0xB8
    char tChannel[8];                       // 0xC0
};

struct String_141186170;
void sub_00000001411C5510(unsigned int nConnection, const String_141186170& sTarget, const IMessage_1411C5510* pRequest, const Payload_1412F4B00& tCallback);   // 0x00000001411C5510

struct Requester_14108F8F0
{
    char pad00[0x08];
    Owner_14108F8F0* pOwner;                // 0x08

    void Send(Payload_1412F4B00 tReply, unsigned long long nValue);
};

// 0x000000014108F8F0
void Requester_14108F8F0::Send(Payload_1412F4B00 tReply, unsigned long long nValue)
{
    IMessage_1411C5510 tRequest(nValue);
    Payload_1412F4B00 tCallable(Lambda_14108F8F0{ this, tReply });
    sub_00000001411C5510(pOwner->pContext->pId->nId, *(const String_141186170*)pOwner->tChannel, (const IMessage_1411C5510*)&tRequest, *(const Payload_1412F4B00*)(&tCallable));
}
