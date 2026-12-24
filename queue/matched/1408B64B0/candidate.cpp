struct sub_00000001408B0C70_Weak;
int sub_00000001408B0C70(sub_00000001408B0C70_Weak* pWeak);   // 0x00000001408B0C70

static inline unsigned long long Hash_1408B64B0(unsigned int nKey)
{
    unsigned long long nHash = nKey;
    nHash *= 0xff51afd7ed558ccdull;
    nHash ^= nHash >> 33;
    nHash *= 0xc4ceb9fe1a85ec53ull;
    nHash ^= nHash >> 33;
    return nHash;
}

// The handler stored for a key.
struct Callable_1408B64B0
{
    virtual void Destroy(unsigned int nFlags);
    virtual void Invoke(sub_00000001408B0C70_Weak* pArg, const int& nValue);
};

// A tagged small-buffer slot: the callable is inline, or on the heap when bit 0 is set.
union Tagged_1408B64B0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;

    Callable_1408B64B0* Get()
    {
        return bHeap ? (Callable_1408B64B0*)(nValue & ~1ull) : (Callable_1408B64B0*)this;
    }
};

struct Node_1408B64B0
{
    Node_1408B64B0* pNext;                  // 0x00
    unsigned int nKey;                      // 0x08
    Tagged_1408B64B0 tHandler;              // 0x10
};

struct Table_1408B64B0
{
    unsigned long long nBucketCount;        // 0x00
    Node_1408B64B0** ppBuckets;             // 0x08

    Node_1408B64B0* Find(unsigned int nKey)
    {
        if (!ppBuckets)
            return nullptr;
        Node_1408B64B0** ppSlot = &ppBuckets[Hash_1408B64B0(nKey) & (nBucketCount - 1)];
        for (Node_1408B64B0* pNode = *ppSlot; pNode; pNode = *ppSlot)
        {
            if (nKey == pNode->nKey)
                break;
            ppSlot = &pNode->pNext;
        }
        return *ppSlot;
    }
};

struct Dispatcher_1408B64B0
{
    char pad00[0x60];
    Table_1408B64B0 tHandlers;              // 0x60

    void sub_00000001408B64B0(sub_00000001408B0C70_Weak* pArg, int nValue);
};

// Looks up the handler registered for the argument's key and, if there is one, calls it with the argument and the value.
// 0x00000001408B64B0
void Dispatcher_1408B64B0::sub_00000001408B64B0(sub_00000001408B0C70_Weak* pArg, int nValue)
{
    unsigned int nKey = sub_00000001408B0C70(pArg);
    Node_1408B64B0* pNode = tHandlers.Find(nKey);
    if (!pNode)
        return;
    Tagged_1408B64B0* pHandler = &pNode->tHandler;
    char bHeap = pHandler->bHeap;
    if (!(bHeap ? (Callable_1408B64B0*)(pHandler->nValue & ~1ull) : (Callable_1408B64B0*)pHandler))
        return;
    int nCopy = nValue;
    (bHeap ? (Callable_1408B64B0*)(pHandler->nValue & ~1ull) : (Callable_1408B64B0*)pHandler)->Invoke(pArg, nCopy);
}
