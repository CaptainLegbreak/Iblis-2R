// Starts one queued request with the owner's lock let go: counts it as pending, gets its buffer (its own inline one
// when it is a read of kind 1 that may use it, else one from the context's heap), then reads at once (kind 3) or posts
// the read with 0x140B34C20 as the completion. A post that is deferred frees the heap buffer, drops the count and puts
// the request back at the front of its queue (under the lock again) before letting the owner move on; one that
// finished at once is completed here. Returns with the lock held again.
struct CRITICAL_SECTION
{
    char aData[0x28];
};
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(CRITICAL_SECTION* lpCriticalSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(CRITICAL_SECTION* lpCriticalSection);
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

struct Owner_140B325F0
{
    void* sub_0000000140B32460(unsigned int nSize);   // 0x0000000140B32460
    void sub_0000000140B325F0(char* pMemory);   // 0x0000000140B325F0
};

struct Link_140B34B60
{
    Link_140B34B60* pNext;                  // 0x00
    Link_140B34B60* pPrev;                  // 0x08

    void Unlink()
    {
        pPrev->pNext = pNext;
        pNext->pPrev = pPrev;
    }
    void MoveBefore(Link_140B34B60* pWhere)
    {
        Unlink();
        pPrev = pWhere->pPrev;
        pNext = pWhere;
        pWhere->pPrev = this;
        pPrev->pNext = this;
    }
};

struct Request_140B34C20;
struct IReader_140B349A0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual bool Read(void* pKey, void* pBuffer, unsigned int nOffset, unsigned int nSize);   // +0x48
    virtual bool Post(void* pKey, void* pBuffer, unsigned int nOffset, unsigned int nSize,
                      void (*pfnDone)(Request_140B34C20* pRequest, bool bDone), Request_140B34C20* pRequest,
                      bool* pDeferred);   // +0x50
};

struct Context_140B349A0
{
    unsigned char aUnknown000[0x890];
    Owner_140B325F0 tHeap;                  // 0x890
    unsigned char aUnknown891[0x9F8 - 0x891];
    IReader_140B349A0* pReader;             // 0x9F8
};

struct Request_140B34B60
{
    unsigned char aUnknown00[0x08];
    unsigned char aKey[0x20];               // 0x08
    int nType;                              // 0x28
    unsigned char aUnknown2C[0x38 - 0x2C];
    unsigned int nOffset;                   // 0x38
    unsigned int nSize;                     // 0x3C
    unsigned char aUnknown40[0x08];
    void* pInline;                          // 0x48
    bool bNoInline;                         // 0x50
    unsigned char nKind;                    // 0x51
    unsigned char aUnknown52[2];
    unsigned int nFlags;                    // 0x54
    unsigned char aUnknown58[0x78 - 0x58];
    void* pData;                            // 0x78
    Link_140B34B60 tLink;                   // 0x80
};

struct Owner_140B34B60
{
    Context_140B349A0* pContext;            // 0x00
    Link_140B34B60 aQueues[4];              // 0x08, one per priority
    unsigned char aFreeList[0x98];          // 0x48
    CRITICAL_SECTION tLock;                 // 0xE0
    unsigned int nMaxPending;               // 0x108
    long volatile nPending;                 // 0x10C
};

void sub_0000000140B34B60(Owner_140B34B60* pOwner, Request_140B34B60* pRequest, bool bFlag);   // 0x0000000140B34B60
void sub_0000000140B348B0(Owner_140B34B60* pOwner);   // 0x0000000140B348B0
void sub_0000000140B34C20(Request_140B34C20* pRequest, bool bDone);   // 0x0000000140B34C20
// iblis: differs record types spelled by this unit

// 0x0000000140B349A0
void sub_0000000140B349A0(Owner_140B34B60* pOwner, Request_140B34B60* pRequest)
{
    bool bDeferred;
    LeaveCriticalSection(&pOwner->tLock);
    _InterlockedExchangeAdd(&pOwner->nPending, 1);
    if (!pRequest->pData)
    {
        const bool bMayUseInline = (bool)((pRequest->nFlags >> 1) & 1) || (!(pRequest->nFlags & 1) && !pRequest->bNoInline);
        if (pRequest->nType == 1 && bMayUseInline)
            pRequest->pData = pRequest->pInline;
        else
            pRequest->pData = pOwner->pContext->tHeap.sub_0000000140B32460(pRequest->nSize);
    }
    if (pRequest->nKind == 3)
    {
        const bool bDone = pOwner->pContext->pReader->Read(pRequest->aKey, pRequest->pData, pRequest->nOffset, pRequest->nSize);
        sub_0000000140B34C20((Request_140B34C20*)pRequest, bDone);
    }
    else
    {
        bDeferred = false;
        const bool bDone = pOwner->pContext->pReader->Post(pRequest->aKey, pRequest->pData, pRequest->nOffset, pRequest->nSize,
                                                           sub_0000000140B34C20, (Request_140B34C20*)pRequest, &bDeferred);
        if (bDeferred)
        {
            void* pData = pRequest->pData;
            if (pData && pData != pRequest->pInline)
            {
                pOwner->pContext->tHeap.sub_0000000140B325F0((char*)pData);
                pRequest->pData = nullptr;
            }
            _InterlockedExchangeAdd(&pOwner->nPending, -1);
            EnterCriticalSection(&pOwner->tLock);
            pRequest->tLink.MoveBefore(pOwner->aQueues[pRequest->nKind].pNext);
            sub_0000000140B348B0(pOwner);
            return;
        }
        if (bDone)
            sub_0000000140B34B60(pOwner, pRequest, bDone);
    }
    EnterCriticalSection(&pOwner->tLock);
}
