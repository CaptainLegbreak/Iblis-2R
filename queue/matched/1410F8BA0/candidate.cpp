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
extern const char g_0000000141788AB8[];   // 0x0000000141788AB8
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141F2E6B8
extern IAllocator* g_pAllocator;   // 0x0000000141F2E780
extern char g_00000001417E16E0[];   // 0x00000001417E16E0
extern void* g_00000001417CBD98[];   // 0x00000001417CBD98
extern char g_00000001417E2220[];   // 0x00000001417E2220

// Installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_0000000141788AB8;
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
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005F1C0(Tagged14005F1C0* pTagged);   // 0x000000014005F1C0
unsigned long long* sub_000000014008F8C0(unsigned long long* pTo, const unsigned long long* pFrom);   // 0x000000014008F8C0
void sub_0000000140A7CCF0(void* pMember);   // 0x0000000140A7CCF0

struct Metadata_1410F8BA0
{
    void* pData;

    Metadata_1410F8BA0() : pData(nullptr) {}
    ~Metadata_1410F8BA0() { sub_0000000140A7CCF0(this); }
};

// An account id: one 32-bit number.
struct Message_141175800
{
    void** pVtbl;                           // 0x00
    void* pMetadata;                        // 0x08
    unsigned nHasBits;                      // 0x10
    int nCachedSize;                        // 0x14
    unsigned n18;                           // 0x18

    __forceinline Message_141175800(const Message_141175800& tFrom) : pVtbl(g_00000001417CBD98), pMetadata(nullptr)
    {
        nCachedSize = 0;
        n18 = 0;
        memset(&nHasBits, 0, sizeof(nHasBits));
        MergeFrom(&tFrom);
    }
    void MergeFrom(const Message_141175800* pFrom);   // 0x0000000141175800
};

struct Object_14122A130
{
    virtual void* DeletingDestructor(unsigned int nFlags);
};
struct Target_1410F8BA0
{
    const void* pVtbl;                      // 0x00
    void* pMetadata;                        // 0x08
    unsigned aHasBits[1];                   // 0x10
    int nCachedSize;                        // 0x14
    unsigned long long n18;                 // 0x18

    Target_1410F8BA0() : pVtbl(g_00000001417E16E0), pMetadata(nullptr)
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

struct Deletable_000000014122BDE0;
extern Deletable_000000014122BDE0* UnblockPlayerRequest_default_instance_;   // 0x0000000141E10000

struct Message_000000014122E490
{
    void MergeFrom(const Message_000000014122E490& from);   // 0x000000014122E490
};

// The request: the account to act on.
struct Request_1410F8BA0
{
    void** pVtbl;                           // 0x00
    Metadata_1410F8BA0 tMetadata;           // 0x08
    unsigned aHasBits[1];                   // 0x10
    int nCachedSize;                        // 0x14
    Target_1410F8BA0* pTarget;              // 0x18

    inline Request_1410F8BA0() : pVtbl((void**)g_00000001417E2220)
    {
        nCachedSize = 0;
        pTarget = nullptr;
        memset(aHasBits, 0, sizeof(aHasBits));
    }
    Target_1410F8BA0* mutable_target()
    {
        aHasBits[0] |= 1;
        if (!pTarget)
            pTarget = new (GetAllocator()->Allocate(sizeof(Target_1410F8BA0), 0x10)) Target_1410F8BA0;
        return pTarget;
    }
    inline ~Request_1410F8BA0()
    {
        pVtbl = (void**)g_00000001417E2220;
        if ((void*)this != (void*)UnblockPlayerRequest_default_instance_)
        {
            if (pTarget)
                ((Object_14122A130*)pTarget)->DeletingDestructor(1);
        }
    }
};
// The copy the callback keeps.
struct Kept_1410F8BA0
{
    void** pVtbl;                           // 0x00
    void* pMetadata;                        // 0x08
    unsigned nHasBits;                      // 0x10
    int nCachedSize;                        // 0x14
    void* pTarget;                          // 0x18

    __forceinline Kept_1410F8BA0(const Request_1410F8BA0& tFrom) : pVtbl((void**)g_00000001417E2220), pMetadata(nullptr)
    {
        nHasBits = 0;
        nCachedSize = 0;
        pTarget = nullptr;
        ((Message_000000014122E490*)this)->MergeFrom((const Message_000000014122E490&)tFrom);
    }
};

struct IPayload_14122F2F0
{
    virtual void Destroy(int nFlags);
};
struct Bound_1410F9D70;
void Impl_1410F9D70(void* pEvent, void* pSource);   // 0x00000001410F9D70

struct Payload_1413832F0
{
    unsigned long long nValue;              // 0x00
    char aStorage[0x20];

    __forceinline Payload_1413832F0(const Payload_1413832F0& tOther) : nValue(1) { sub_000000014008F8C0(&nValue, &tOther.nValue); }
    __forceinline Payload_1413832F0(const Bound_1410F9D70& tBound) : nValue(1)
    {
        IAllocator_415AEB00* pAllocator = sub_0000000140BB4BD0();
        void* (*pfnAlloc)(IAllocator_415AEB00*, unsigned long long, unsigned long long) =
            (void* (*)(IAllocator_415AEB00*, unsigned long long, unsigned long long))(*(void***)pAllocator)[1];
        void* pWhere = pfnAlloc(pAllocator, 0x70, 16);
        if (pWhere != this)
            nValue = (unsigned long long)pWhere | 1;
        Impl_1410F9D70(pWhere, (void*)&tBound);
    }
    IPayload_14122F2F0* Get() { return (*(unsigned char*)&nValue & 1) ? (IPayload_14122F2F0*)(nValue & ~1ull) : (IPayload_14122F2F0*)this; }
    __forceinline ~Payload_1413832F0()
    {
        IPayload_14122F2F0* pObject = Get();
        if (pObject)
        {
            pObject->Destroy(0);
            sub_000000014005F1C0((Tagged14005F1C0*)this);
        }
    }
};
struct KeptCallback_1410F8BA0
{
    unsigned long long nValue;              // 0x00
    void* pInline0;                         // 0x08
    void* pInline1;
    void* pInline2;
    void* pInline3;

    __forceinline KeptCallback_1410F8BA0(const Payload_1413832F0& tOther) : nValue(1) { sub_000000014008F8C0(&nValue, &tOther.nValue); }
};

struct Bound_1410F9D70
{
    Message_141175800 tMessage;             // 0x00
    Kept_1410F8BA0 tValue;                  // 0x20
    KeptCallback_1410F8BA0 tCallback;       // 0x40

    __forceinline Bound_1410F9D70(const Message_141175800& tAccount, const Request_1410F8BA0& tRequest, const Payload_1413832F0& tDone)
        : tMessage(tAccount), tValue(tRequest), tCallback(tDone) {}
    ~Bound_1410F9D70();   // 0x00000001410F8DA0
};

struct String_14122F2F0;
struct IMessage_14122F2F0;
void sub_000000014122F2F0(unsigned int nConnection, const String_14122F2F0& sTarget, const IMessage_14122F2F0* pRequest, const Payload_1413832F0& tCallback);   // 0x000000014122F2F0

struct Service_1410F8BA0
{
    void* pUnknown00;
    unsigned int nConnection;               // 0x08
};
struct Services_1410F8BA0
{
    char aUnknown00[0x148];
    Service_1410F8BA0* pService;            // 0x148
};
struct Client_1410F8BA0
{
    char aUnknown00[0xB8];
    Services_1410F8BA0* pServices;          // 0xB8
};
struct Owner_1410F8BA0
{
    void* pUnknown00;                       // 0x00
    Client_1410F8BA0* pClient;              // 0x08
    char aUnknown10[0x38];                  // 0x10
    char sTarget[0x28];                     // 0x48
};

// Sends a request about one account; the callback keeps the account, the request and the caller's callback.
// 0x00000001410F8BA0
void sub_00000001410F8BA0(Owner_1410F8BA0* pOwner, const Message_141175800& tAccount, const Payload_1413832F0& tCallback)
{
    Request_1410F8BA0 tRequest;
    tRequest.mutable_target()->set_18(tAccount.n18);
     { Payload_1413832F0 tJob(Bound_1410F9D70(tAccount, tRequest, tCallback));
        sub_000000014122F2F0(pOwner->pClient->pServices->pService->nConnection, *(const String_14122F2F0*)pOwner->sTarget, (const IMessage_14122F2F0*)&tRequest, tJob); }
}
