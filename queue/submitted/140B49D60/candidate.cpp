void sub_0000000140BD1C10(const char* szChannel, int nLevel, const char* szFile, int nLine, const char* szFormat, ...);   // 0x0000000140BD1C10
extern const char* g_0000000141D1C640[];   // 0x0000000141D1C640
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)
struct OpId_140B49D60
{
    unsigned long long n;
};

struct Tact_140B49D60;
struct Op_140B49D60;

// A reference-counted async operation.
struct Op_140B49D60
{
    virtual void Slot0();
    virtual void Destroy();                 // 0x08

    long volatile nRefs;                    // 0x08
    char pad_000C[4];
    Tact_140B49D60* pTact;                          // 0x10
    OpId_140B49D60 nId;                             // 0x18
    void (*pfDone)(void* pContext, Tact_140B49D60* pTact, OpId_140B49D60 nId);   // 0x20
    void* pContext;                         // 0x28
    unsigned char nResult;                  // 0x30
    bool bPending;                          // 0x31
    bool bCancelled;                        // 0x32
    char pad_0033[5];
    void* tWaiters;                         // 0x38
};

struct OpRef_140B49D60
{
    Op_140B49D60* p;

    OpRef_140B49D60(Op_140B49D60* pOp) : p(pOp)
    {
        if (p)
            _InterlockedExchangeAdd(&p->nRefs, 1);
    }
    ~OpRef_140B49D60()
    {
        if (p && _InterlockedExchangeAdd(&p->nRefs, -1) == 1)
            p->Destroy();
    }
};

struct ThreadLock_140B2C8B0;
ThreadLock_140B2C8B0* sub_0000000140B2C8B0(ThreadLock_140B2C8B0* pLock);   // 0x0000000140B2C8B0

struct Tact_140B49D60
{
    void* p0000;
};

struct Link_140B49D60
{
    Link_140B49D60* pNext;                          // 0x00
    Link_140B49D60* pPrev;                          // 0x08

    __forceinline void Unlink()
    {
        pPrev->pNext = pNext;
        pNext->pPrev = pPrev;
        pPrev = this;
        pNext = this;
    }
    __forceinline ~Link_140B49D60() { Unlink(); }
};

// A download in the tact instance's queue.
struct Request_140B49D60
{
    unsigned long long n00;                 // 0x00
    Link_140B49D60 tLink;                           // 0x08
    int nIndex;                             // 0x18
    char pad_001C[0x0C];
    unsigned char aKey[0x10];               // 0x28
    char pad_0038[0x10];
    unsigned long long nOffset;             // 0x48
};

struct IAllocator_140B49D60
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, int nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);       // 0x20
};
IAllocator_140B49D60* sub_0000000140B2F040();   // 0x0000000140B2F040
// iblis: differs the same object, seen through the types this unit names

struct Status_140B49D60
{
    int n;
    bool IsOk() const { const int nCode = n; return !(nCode != 200 && nCode != 204 && nCode != 206 && nCode != 0); }
};
namespace Known_140B41BA0
{
// The error a download's status stands for: an HTTP code, or one of the client's own.
// 0x0000000140B41BA0
static __declspec(noinline) unsigned char sub_0000000140B41BA0(const Status_140B49D60& tStatus)
{
    switch (tStatus.n)
    {
    case -2: return 0x11;
    case 0: return 2;
    case 200: case 204: case 206: return 0;
    case 403: return 1;
    case 404: case 416: return 6;
    case 500: case 502: case 503: case 504: return 1;
    case 100: case 402:
    default: return 1;
    }
}
}
struct FileStream_140B49D60;
void sub_0000000140B54E50(FileStream_140B49D60* pStream);   // 0x0000000140B54E50

// Who a download reports to.
struct Listener_140B49D60
{
    virtual void OnDone(Request_140B49D60* pRequest, const Status_140B49D60& tStatus);
};

inline void Delete_140B49D60(Request_140B49D60* p)
{
    IAllocator_140B49D60* const pAllocator = sub_0000000140B2F040();
    if (p > nullptr)
    {
        p->tLink.Unlink();
        pAllocator->Free(p);
    }
}

__forceinline void Reset(Request_140B49D60*& p)
{
    Delete_140B49D60(p);
    p = nullptr;
}

__forceinline void Reset2(Request_140B49D60** p)
{
    Delete_140B49D60(*p);
    *p = nullptr;
}
__forceinline void Reset3(Request_140B49D60*& p)
{
    IAllocator_140B49D60* const pAllocator = sub_0000000140B2F040();
    if (p)
    {
        p->tLink.Unlink();
        pAllocator->Free(p);
    }
    p = nullptr;
}
__forceinline void DeleteVoid(void* pMemory)
{
    IAllocator_140B49D60* const pAllocator = sub_0000000140B2F040();
    if (pMemory)
    {
        ((Request_140B49D60*)pMemory)->tLink.Unlink();
        pAllocator->Free(pMemory);
    }
}
__forceinline void Reset4(Request_140B49D60*& p)
{
    DeleteVoid(p);
    p = nullptr;
}
__forceinline void Reset5(Request_140B49D60** p)
{
    DeleteVoid(*p);
    *p = nullptr;
}
__forceinline int Index(const Request_140B49D60* p) { return p->nIndex; }

struct SpanStreamer_140B49D60 : Op_140B49D60, Listener_140B49D60
{
    char pad_0048[0xA0];
    char tStream[0x1F8];                    // 0xE8
    Request_140B49D60* pActive;                     // 0x2E0
    unsigned char nDownloadError;           // 0x2E8
    int nDownloadIndex;                     // 0x2EC

    inline bool Has() const { return pActive > nullptr; }
    inline bool IsFor(const Request_140B49D60* pRequest) const { return pActive > nullptr && pActive == pRequest; }
    inline void Drop()
    {
        Delete_140B49D60(pActive);
        pActive = nullptr;
    }

    __forceinline void OnDone(Request_140B49D60* pRequest, const Status_140B49D60& tStatus) override
    {
        const unsigned char nError = Known_140B41BA0::sub_0000000140B41BA0(tStatus);
        Op_140B49D60* const pOp = this;
        void** pLock = (void**)sub_0000000140B2C8B0((ThreadLock_140B2C8B0*)&pOp->tWaiters);
        OpRef_140B49D60 tKeep(pOp);
        if (pActive > nullptr && pActive == pRequest)
        {
            if (!tStatus.IsOk())
                sub_0000000140BD1C10("tact", 4, "<>", 0, "Span stream download failed. Error (%u): %s", (unsigned int)nError, g_0000000141D1C640[nError]);
            nDownloadError = nError;
            Request_140B49D60* const pOld = pActive;
            nDownloadIndex = pOld->nIndex;
            Delete_140B49D60(pOld);
            pActive = nullptr;
            sub_0000000140B54E50((FileStream_140B49D60*)tStream);
        }
        if (pLock)
            *pLock = nullptr;
    }
};

// The download of a span has ended.
// 0x0000000140B49D60
void sub_0000000140B49D60(Listener_140B49D60* pListener, Request_140B49D60* pRequest, Status_140B49D60 tStatus)
{
    ((SpanStreamer_140B49D60*)((char*)pListener - 0x40))->SpanStreamer_140B49D60::OnDone(pRequest, tStatus);
}
