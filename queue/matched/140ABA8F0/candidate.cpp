struct Link_140ABABA0
{
    Link_140ABABA0* pNext;                  // 0x00
    Link_140ABABA0* pPrev;                  // 0x08

    void Unlink()
    {
        pPrev->pNext = pNext;
        pNext->pPrev = pPrev;
        pPrev = this;
        pNext = this;
    }
};

struct Request_140ABABA0
{
    unsigned char aUnknown00[0x80];
    Link_140ABABA0 tLink;                   // 0x80

    static Request_140ABABA0* FromLink(Link_140ABABA0* pLink)
    {
        return reinterpret_cast<Request_140ABABA0*>(reinterpret_cast<char*>(pLink) - 0x80);
    }
};

struct Owner_140ABABA0
{
    void* pContext;                         // 0x00
    Link_140ABABA0 aQueues[4];              // 0x08, one per priority
    unsigned char aFreeList[0x98];          // 0x48
    unsigned char aLock[0x28];              // 0xE0
    unsigned int nMaxPending;               // 0x108
    long volatile nPending;                 // 0x10C
    bool bStarting;                         // 0x110
};

void sub_0000000140ABA9E0(Owner_140ABABA0* pOwner, Request_140ABABA0* pRequest);   // 0x0000000140ABA9E0

inline Request_140ABABA0* First(Link_140ABABA0* pQueue)
{
    return pQueue->pNext != pQueue ? Request_140ABABA0::FromLink(pQueue->pNext) : nullptr;
}

inline Request_140ABABA0* PopNext(Owner_140ABABA0* pOwner, long long& i)
{
    if ((unsigned int)pOwner->nPending >= pOwner->nMaxPending)
        return nullptr;
    for (i = 3; i >= 0; --i)
    {
        Link_140ABABA0* pQueue = &pOwner->aQueues[i];
        if (pQueue->pNext != pQueue)
        {
            Link_140ABABA0* pLink = pQueue->pNext;
            Request_140ABABA0* pRequest = Request_140ABABA0::FromLink(pLink);
            pLink->Unlink();
            if (pRequest)
                return pRequest;
        }
    }
    return nullptr;
}

// Starts queued requests, highest priority first, while fewer than the limit are pending; stops when a request is
// still first in its queue after starting it.
// 0x0000000140ABA8F0
void sub_0000000140ABA8F0(Owner_140ABABA0* pOwner)
{
    if (pOwner->bStarting)
        return;
    Request_140ABABA0* pRequest;
    long long i;
    do
    {
        if ((unsigned int)pOwner->nPending >= pOwner->nMaxPending)
            break;
        pRequest = PopNext(pOwner, i);
        if (!pRequest)
            break;
        pOwner->bStarting = true;
        sub_0000000140ABA9E0(pOwner, pRequest);
        pOwner->bStarting = false;
    } while (First(&pOwner->aQueues[i]) != pRequest);
}
