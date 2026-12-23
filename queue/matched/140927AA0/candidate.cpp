struct sub_0000000140922260_Weak;
int sub_0000000140922260(sub_0000000140922260_Weak* pWeak);   // 0x0000000140922260

static inline unsigned long long Hash_140927AA0(unsigned int nKey)
{
    unsigned long long nHash = nKey;
    nHash *= 0xff51afd7ed558ccdull;
    nHash ^= nHash >> 33;
    nHash *= 0xc4ceb9fe1a85ec53ull;
    nHash ^= nHash >> 33;
    return nHash;
}

// The handler stored for a key.
struct Callable_140927AA0
{
    virtual void Destroy(unsigned int nFlags);
    virtual void Invoke(sub_0000000140922260_Weak* pArg, const int& nValue);
};

// A tagged small-buffer slot: the callable is inline, or on the heap when bit 0 is set.
union Tagged_140927AA0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;

    Callable_140927AA0* Get()
    {
        return bHeap ? (Callable_140927AA0*)(nValue & ~1ull) : (Callable_140927AA0*)this;
    }
};

struct Node_140927AA0
{
    Node_140927AA0* pNext;                  // 0x00
    unsigned int nKey;                      // 0x08
    Tagged_140927AA0 tHandler;              // 0x10
};

struct Table_140927AA0
{
    unsigned long long nBucketCount;        // 0x00
    Node_140927AA0** ppBuckets;             // 0x08

    Node_140927AA0* Find(unsigned int nKey)
    {
        if (!ppBuckets)
            return nullptr;
        Node_140927AA0** ppSlot = &ppBuckets[Hash_140927AA0(nKey) & (nBucketCount - 1)];
        for (Node_140927AA0* pNode = *ppSlot; pNode; pNode = *ppSlot)
        {
            if (nKey == pNode->nKey)
                break;
            ppSlot = &pNode->pNext;
        }
        return *ppSlot;
    }
};

struct Dispatcher_140927AA0
{
    char pad00[0x60];
    Table_140927AA0 tHandlers;              // 0x60

    void sub_0000000140927AA0(sub_0000000140922260_Weak* pArg, int nValue);
};

// Looks up the handler registered for the argument's key and, if there is one, calls it with the argument and the value.
// 0x0000000140927AA0
void Dispatcher_140927AA0::sub_0000000140927AA0(sub_0000000140922260_Weak* pArg, int nValue)
{
    unsigned int nKey = sub_0000000140922260(pArg);
    Node_140927AA0* pNode = tHandlers.Find(nKey);
    if (!pNode)
        return;
    Tagged_140927AA0* pHandler = &pNode->tHandler;
    char bHeap = pHandler->bHeap;
    if (!(bHeap ? (Callable_140927AA0*)(pHandler->nValue & ~1ull) : (Callable_140927AA0*)pHandler))
        return;
    int nCopy = nValue;
    (bHeap ? (Callable_140927AA0*)(pHandler->nValue & ~1ull) : (Callable_140927AA0*)pHandler)->Invoke(pArg, nCopy);
}
