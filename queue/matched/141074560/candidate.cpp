// iblis: std:c++17
extern "C" void* memset(void*, int, unsigned long long);
#pragma intrinsic(memset)
struct IAllocator
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct DefaultAllocator
{
    const void* pVtbl;
};
extern const char g_000000014169B820[];   // 0x000000014169B820
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141E3F448
extern IAllocator* g_pAllocator;   // 0x0000000141E3F510
extern char g_00000001416F4138[];   // 0x00000001416F4138
extern void* g_00000001416DE3E8[];   // 0x00000001416DE3E8
extern char g_00000001416F4D10[];   // 0x00000001416F4D10

// Installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_000000014169B820;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}

inline void* operator new(unsigned long long, void* pWhere) noexcept { return pWhere; }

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
unsigned long long* sub_000000014007FF80(unsigned long long* pTo, const unsigned long long* pFrom);   // 0x000000014007FF80
void sub_0000000140A02FE0(void* pMember);   // 0x0000000140A02FE0

struct Metadata_141074560
{
    void* pData;

    Metadata_141074560() : pData(nullptr) {}
    ~Metadata_141074560() { sub_0000000140A02FE0(this); }
};

// An account id: one 32-bit number.
struct Message_1410F1350
{
    void** pVtbl;                           // 0x00
    void* pMetadata;                        // 0x08
    unsigned nHasBits;                      // 0x10
    int nCachedSize;                        // 0x14
    unsigned n18;                           // 0x18

    __forceinline Message_1410F1350(const Message_1410F1350& tFrom) : pVtbl(g_00000001416DE3E8), pMetadata(nullptr)
    {
        nCachedSize = 0;
        n18 = 0;
        memset(&nHasBits, 0, sizeof(nHasBits));
        MergeFrom(&tFrom);
    }
    void MergeFrom(const Message_1410F1350* pFrom);   // 0x00000001410F1350
};

struct Object_1411A58C0
{
    virtual void* DeletingDestructor(unsigned int nFlags);
};
struct Target_141074560
{
    const void* pVtbl;                      // 0x00
    void* pMetadata;                        // 0x08
    unsigned aHasBits[1];                   // 0x10
    int nCachedSize;                        // 0x14
    unsigned long long n18;                 // 0x18

    Target_141074560() : pVtbl(g_00000001416F4138), pMetadata(nullptr)
    {
        nCachedSize = 0;
        n18 = 0;
        aHasBits[0] = 0;
    }
    void set_18(unsigned long long n)
    {
        aHasBits[0] |= 1;
        n18 = n;
    }
};

struct Deletable_00000001411A7570;
extern Deletable_00000001411A7570* BlockPlayerRequest_default_instance_;   // 0x0000000141D20DC0

struct Message_00000001411A9510
{
    void MergeFrom(const Message_00000001411A9510& from);   // 0x00000001411A9510
};

// The request: the account to act on.
struct Request_141074560
{
    void** pVtbl;                           // 0x00
    Metadata_141074560 tMetadata;           // 0x08
    unsigned aHasBits[1];                   // 0x10
    int nCachedSize;                        // 0x14
    Target_141074560* pTarget;              // 0x18

    inline Request_141074560() : pVtbl((void**)g_00000001416F4D10)
    {
        nCachedSize = 0;
        pTarget = nullptr;
        memset(aHasBits, 0, sizeof(aHasBits));
    }
    Target_141074560* mutable_target()
    {
        aHasBits[0] |= 1;
        if (!pTarget)
            pTarget = new (GetAllocator()->Allocate(sizeof(Target_141074560), 0x10)) Target_141074560;
        return pTarget;
    }
    inline ~Request_141074560()
    {
        pVtbl = (void**)g_00000001416F4D10;
        if ((void*)this != (void*)BlockPlayerRequest_default_instance_)
        {
            if (pTarget)
                ((Object_1411A58C0*)pTarget)->DeletingDestructor(1);
        }
    }
};
// The copy the callback keeps.
struct Kept_141074560
{
    void** pVtbl;                           // 0x00
    void* pMetadata;                        // 0x08
    unsigned nHasBits;                      // 0x10
    int nCachedSize;                        // 0x14
    void* pTarget;                          // 0x18

    __forceinline Kept_141074560(const Request_141074560& tFrom) : pVtbl((void**)g_00000001416F4D10), pMetadata(nullptr)
    {
        nHasBits = 0;
        nCachedSize = 0;
        pTarget = nullptr;
        ((Message_00000001411A9510*)this)->MergeFrom((const Message_00000001411A9510&)tFrom);
    }
};

struct IPayload_1411AA760
{
    virtual void Destroy(int nFlags);
};
struct Bound_1410758B0;
void Impl_1410758B0(void* pEvent, void* pSource);   // 0x00000001410758B0

struct Payload_1412F4B00
{
    unsigned long long nValue;              // 0x00
    char aStorage[0x20];

    __forceinline Payload_1412F4B00(const Payload_1412F4B00& tOther) : nValue(1) { sub_000000014007FF80(&nValue, &tOther.nValue); }
    __forceinline Payload_1412F4B00(const Bound_1410758B0& tBound) : nValue(1)
    {
        IAllocator_415AEB00* pAllocator = sub_0000000140B3AC60();
        void* (*pfnAlloc)(IAllocator_415AEB00*, unsigned long long, unsigned long long) =
            (void* (*)(IAllocator_415AEB00*, unsigned long long, unsigned long long))(*(void***)pAllocator)[1];
        void* pWhere = pfnAlloc(pAllocator, 0x70, 16);
        if (pWhere != this)
            nValue = (unsigned long long)pWhere | 1;
        Impl_1410758B0(pWhere, (void*)&tBound);
    }
    IPayload_1411AA760* Get() { return (*(unsigned char*)&nValue & 1) ? (IPayload_1411AA760*)(nValue & ~1ull) : (IPayload_1411AA760*)this; }
    __forceinline ~Payload_1412F4B00()
    {
        IPayload_1411AA760* pObject = Get();
        if (pObject)
        {
            pObject->Destroy(0);
            sub_000000014005EF70((Tagged14005F1C0*)this);
        }
    }
};
struct KeptCallback_141074560
{
    unsigned long long nValue;              // 0x00
    void* pInline0;                         // 0x08
    void* pInline1;
    void* pInline2;
    void* pInline3;

    __forceinline KeptCallback_141074560(const Payload_1412F4B00& tOther) : nValue(1) { sub_000000014007FF80(&nValue, &tOther.nValue); }
};

struct Bound_1410758B0
{
    Message_1410F1350 tMessage;             // 0x00
    Kept_141074560 tValue;                  // 0x20
    KeptCallback_141074560 tCallback;       // 0x40

    __forceinline Bound_1410758B0(const Message_1410F1350& tAccount, const Request_141074560& tRequest, const Payload_1412F4B00& tDone)
        : tMessage(tAccount), tValue(tRequest), tCallback(tDone) {}
    ~Bound_1410758B0();   // 0x0000000141074760
};

struct String_141186170;
struct IMessage_1411AA760;
void sub_00000001411AA760(unsigned int nConnection, const String_141186170& sTarget, const IMessage_1411AA760* pRequest, const Payload_1412F4B00& tCallback);   // 0x00000001411AA760

struct Service_141074560
{
    void* pUnknown00;
    unsigned int nConnection;               // 0x08
};
struct Services_141074560
{
    char aUnknown00[0x148];
    Service_141074560* pService;            // 0x148
};
struct Client_141074560
{
    char aUnknown00[0xB8];
    Services_141074560* pServices;          // 0xB8
};
struct Owner_141074560
{
    void* pUnknown00;                       // 0x00
    Client_141074560* pClient;              // 0x08
    char aUnknown10[0x38];                  // 0x10
    char sTarget[0x28];                     // 0x48
};

// Sends a request about one account; the callback keeps the account, the request and the caller's callback.
// 0x0000000141074560
void sub_0000000141074560(Owner_141074560* pOwner, const Message_1410F1350& tAccount, const Payload_1412F4B00& tCallback)
{
    Request_141074560 tRequest;
    tRequest.mutable_target()->set_18(tAccount.n18);
     { Payload_1412F4B00 tJob(Bound_1410758B0(tAccount, tRequest, tCallback));
        sub_00000001411AA760(pOwner->pClient->pServices->pService->nConnection, *(const String_141186170*)pOwner->sTarget, (const IMessage_1411AA760*)&tRequest, tJob); }
}
