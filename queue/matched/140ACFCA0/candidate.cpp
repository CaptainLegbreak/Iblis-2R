void sub_0000000140B57020(const char* szChannel, int nLevel, const char* szFile, int nLine, const char* szFormat, ...);   // 0x0000000140B57020
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)
struct OpId_140ACFCA0
{
    unsigned long long n;
};

struct Tact_140ACFCA0;
struct Op_140ACFCA0;

// A reference-counted async operation.
struct Op_140ACFCA0
{
    virtual void Slot0();
    virtual void Destroy();                 // 0x08

    long volatile nRefs;                    // 0x08
    char pad_000C[4];
    Tact_140ACFCA0* pTact;                          // 0x10
    OpId_140ACFCA0 nId;                             // 0x18
    void (*pfDone)(void* pContext, Tact_140ACFCA0* pTact, OpId_140ACFCA0 nId);   // 0x20
    void* pContext;                         // 0x28
    unsigned char nResult;                  // 0x30
    bool bPending;                          // 0x31
    bool bCancelled;                        // 0x32
    char pad_0033[5];
    void* tWaiters;                         // 0x38
};

struct OpRef_140ACFCA0
{
    Op_140ACFCA0* p;

    OpRef_140ACFCA0(Op_140ACFCA0* pOp) : p(pOp)
    {
        if (p)
            _InterlockedExchangeAdd(&p->nRefs, 1);
    }
    ~OpRef_140ACFCA0()
    {
        if (p && _InterlockedExchangeAdd(&p->nRefs, -1) == 1)
            p->Destroy();
    }
};

struct ThreadLock_140AB2810;
ThreadLock_140AB2810* sub_0000000140AB2810(ThreadLock_140AB2810* pLock);   // 0x0000000140AB2810

struct Guard_140ACFCA0
{
    void** p;

    __forceinline Guard_140ACFCA0(void** pOwner) : p((void**)sub_0000000140AB2810((ThreadLock_140AB2810*)pOwner)) {}
    __forceinline ~Guard_140ACFCA0()
    {
        if (p)
            *p = nullptr;
    }
};

struct Guard2_140ACFCA0
{
    void** p;

    __forceinline Guard2_140ACFCA0(void** pLock) : p(pLock) {}
    __forceinline ~Guard2_140ACFCA0()
    {
        if (p)
            *p = nullptr;
    }
};

// Keeps the operation alive and locked.
struct Keep_140ACFCA0
{
    OpRef_140ACFCA0 tRef;
    void** pLock;

    __forceinline Keep_140ACFCA0(Op_140ACFCA0* pOp)
        : pLock((void**)sub_0000000140AB2810((ThreadLock_140AB2810*)&pOp->tWaiters)), tRef(pOp) {}
    __forceinline ~Keep_140ACFCA0()
    {
        if (pLock)
            *pLock = nullptr;
    }
};

struct Cache_140ACFCA0;
struct Tact_140ACFCA0
{
    char pad_0000[0x838];
    char tCache[0x55];                      // 0x838
    bool bCache;                            // 0x88D

    inline Cache_140ACFCA0* Cache() { return bCache ? (Cache_140ACFCA0*)tCache : nullptr; }
    inline Cache_140ACFCA0* CacheIf()
    {
        if (!bCache)
            return nullptr;
        return (Cache_140ACFCA0*)tCache;
    }
};

struct Link_140ACFCA0
{
    Link_140ACFCA0* pNext;                          // 0x00
    Link_140ACFCA0* pPrev;                          // 0x08
};

// A download in the tact instance's queue.
struct Request_140ACFCA0
{
    unsigned long long n00;                 // 0x00
    Link_140ACFCA0 tLink;                           // 0x08
    int nIndex;                             // 0x18
    char pad_001C[0x0C];
    unsigned char aKey[0x10];               // 0x28
    char pad_0038[0x10];
    unsigned long long nOffset;             // 0x48
};

struct Cache_140ACFCA0;
void sub_0000000140AC9E80(void* pData, unsigned int nSize, unsigned long long nOffset, Cache_140ACFCA0* pCache, const unsigned char* pKey);   // 0x0000000140AC9E80
struct FileStream_140ACFCA0;
bool sub_0000000140ADAD30(FileStream_140ACFCA0* pStream, void* pData, unsigned int nSize);   // 0x0000000140ADAD30

// Who a download reports to.
struct Listener_140ACFCA0
{
    virtual bool OnData(Request_140ACFCA0* pRequest, void* pData, unsigned int nSize);
};

struct SpanStreamer_140ACFCA0 : Op_140ACFCA0, Listener_140ACFCA0
{
    char pad_0048[8];
    unsigned char nState;                   // 0x50
    char pad_0051[0x97];
    char tStream[0x10];                     // 0xE8
    unsigned int nHeaderSize;               // 0xF8
    char pad_00FC[0x12C];
    int nStreamState;                       // 0x228
    char pad_022C[0x2C];
    unsigned int nStreamed;                 // 0x258
    char pad_025C[0x84];
    Request_140ACFCA0* pActive;                     // 0x2E0

    __forceinline bool OnData(Request_140ACFCA0* pRequest, void* pData, unsigned int nSize) override
    {
        Op_140ACFCA0* const pOp = this;
        void** pLock = (void**)sub_0000000140AB2810((ThreadLock_140AB2810*)&pOp->tWaiters);
        OpRef_140ACFCA0 tKeep(pOp);
        const bool bContinue = Handle(pRequest, pData, nSize);
        Unlock(pLock);
        return bContinue;
    }

    __forceinline static void Push(FileStream_140ACFCA0* pStream, void* pData, unsigned int nSize)
    {
        if (!sub_0000000140ADAD30(pStream, pData, nSize))
            sub_0000000140B57020("tact", 4, "<>", 0, "Streamer reported bad encoding header.");
    }
    __forceinline static void Push(FileStream_140ACFCA0& tInto, void* pData, unsigned int nSize)
    {
        if (!sub_0000000140ADAD30(&tInto, pData, nSize))
            sub_0000000140B57020("tact", 4, "<>", 0, "Streamer reported bad encoding header.");
    }

    __forceinline void Push(void* pData, unsigned int nSize)
    {
        if (!sub_0000000140ADAD30((FileStream_140ACFCA0*)tStream, pData, nSize))
            sub_0000000140B57020("tact", 4, "<>", 0, "Streamer reported bad encoding header.");
    }

    static __forceinline void Unlock(void** pLock)
    {
        if (pLock)
            *pLock = nullptr;
    }

    inline unsigned int Position() const
    {
        return nStreamState == 6 ? nStreamed + nHeaderSize : nStreamed;
    }
    static inline unsigned long long At(unsigned long long nBase, unsigned int nOffset) { return nBase + nOffset; }

    __forceinline bool Handle(Request_140ACFCA0* pRequest, void* pData, unsigned int nSize)
    {
        if (!(!bCancelled && pActive && pActive == pRequest))
            return false;
        FileStream_140ACFCA0* const pStream = (FileStream_140ACFCA0*)tStream;
        const unsigned int nOffset = Position();
        Cache_140ACFCA0* const pCache = pTact->Cache();
        if (pCache)
            sub_0000000140AC9E80(pData, nSize, At(pRequest->nOffset, nOffset), pCache, pRequest->aKey);
        if (!sub_0000000140ADAD30(pStream, pData, nSize))
            sub_0000000140B57020("tact", 4, "<>", 0, "Streamer reported bad encoding header.");
        return true;
    }
};

// Data has come in for a span; false stops the download.
// 0x0000000140ACFCA0
bool sub_0000000140ACFCA0(Listener_140ACFCA0* pListener, Request_140ACFCA0* pRequest, void* pData, unsigned int nSize)
{
    return ((SpanStreamer_140ACFCA0*)((char*)pListener - 0x40))->SpanStreamer_140ACFCA0::OnData(pRequest, pData, nSize);
}
