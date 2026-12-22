// iblis: std:c++17
// 0x1404F14E0's body, in the unit because link-time code generation knew which registers it leaves alone
namespace {
struct Node_1404F14E0
{
    Node_1404F14E0* pNext;                  // 0x00
    unsigned long long nKey;                // 0x08
};

struct Iterator_1404F14E0
{
    Node_1404F14E0* pNode;                  // 0x00
    Node_1404F14E0** ppBucket;              // 0x08
    Node_1404F14E0** ppEnd;                 // 0x10

    Iterator_1404F14E0(Node_1404F14E0* p, Node_1404F14E0** ppB, Node_1404F14E0** ppE)
    {
        pNode = p;
        ppEnd = ppE;
        ppBucket = ppB;
    }
};

struct Map_1404F14E0
{
    unsigned long long nBuckets;            // 0x00
    Node_1404F14E0** pBuckets;              // 0x08

    Iterator_1404F14E0 sub_00000001404F14E0(const unsigned long long& rKey);
};

// find(): the iterator of the key's node, or end() when the map has no node for it.
// 0x00000001404F14E0
__declspec(noinline) Iterator_1404F14E0 Map_1404F14E0::sub_00000001404F14E0(const unsigned long long& rKey)
{
    if (!pBuckets)
        return Iterator_1404F14E0(nullptr, pBuckets + nBuckets, pBuckets + nBuckets);
    unsigned long long nKey = rKey;
    unsigned long long nHash = nKey;
    nHash = (nHash ^ (nHash >> 33)) * 0xFF51AFD7ED558CCDull;
    nHash = (nHash ^ (nHash >> 33)) * 0xC4CEB9FE1A85EC53ull;
    nHash = nHash ^ (nHash >> 33);
    unsigned long long nIndex = nHash & (nBuckets - 1);
    Node_1404F14E0** ppSlot = &pBuckets[nIndex];
    for (Node_1404F14E0* pNode = *ppSlot; pNode && nKey != pNode->nKey; pNode = pNode->pNext)
        ppSlot = &pNode->pNext;
    struct W_pFound_4 { Node_1404F14E0* v; }; W_pFound_4 w_pFound; w_pFound.v = *ppSlot;
    return Iterator_1404F14E0(w_pFound.v, pBuckets + (!w_pFound.v ? nBuckets : nIndex), pBuckets + nBuckets);
}
}

struct ICallable_141337DC0
{
    virtual void Slot0();
    virtual bool Invoke(double&& dTotal, double&& dNow);
};

// A function object: the callable lives inline, or on the heap when the low bit of the first word is set.
struct Function_141337DC0
{
    union
    {
        unsigned long long nStorage;        // 0x00
        unsigned char bOnHeap : 1;          // 0x00
    };
    char aUnk08[0x20];

    ICallable_141337DC0* Get() { return bOnHeap ? (ICallable_141337DC0*)(nStorage & ~1ull) : (ICallable_141337DC0*)this; }
    explicit operator bool() { return Get() != nullptr; }

    bool operator()(double dTotal, double dNow) { return Get()->Invoke(static_cast<double&&>(dTotal), static_cast<double&&>(dNow)); }
};

struct Session_141337DC0
{
    char aUnk00[0xB0];
    Map_1404F14E0 tCancelled;               // 0xB0
};

struct Transfer_141337DC0
{
    Session_141337DC0* pSession;            // 0x000
    char aUnk008[0x78];
    Function_141337DC0 onDownload;          // 0x080
    Function_141337DC0 onUpload;            // 0x0A8
    char aUnk0D0[0x1E8 - 0xD0];
    unsigned long long nId;                 // 0x1E8
};
// The progress check itself; inlined into the callback.
inline int ReportProgress(Transfer_141337DC0* p, double dDownloadTotal, double dDownloadNow, double dUploadTotal, double dUploadNow)
    {
        if (!p)
            return 1;
        if (p->pSession->tCancelled.sub_00000001404F14E0(p->nId).pNode)
            return 1;
        if (p->onDownload && !p->onDownload(dDownloadTotal, dDownloadNow))
            return 1;
        if (p->onUpload && !p->onUpload(dUploadTotal, dUploadNow))
            return 1;
        return 0;
    }

// A transfer's progress callback: tells the two listeners, and returns 1 to stop the transfer when it was cancelled or
// one of them says so.
// 0x0000000141337DC0
int sub_0000000141337DC0(Transfer_141337DC0* pTransfer, double dDownloadTotal, double dDownloadNow, double dUploadTotal, double dUploadNow)
{
    return ReportProgress(pTransfer, dDownloadTotal, dDownloadNow, dUploadTotal, dUploadNow);
}
