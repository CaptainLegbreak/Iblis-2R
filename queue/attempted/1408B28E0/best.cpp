extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
extern "C" long _InterlockedCompareExchange(long volatile* pDest, long nExchange, long nComparand);
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier, _InterlockedExchangeAdd, _InterlockedCompareExchange)

class RefCount_00000001407D5F40
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();

    long volatile nUses;                    // 0x08
    long volatile nWeaks;                   // 0x0C

    bool IncrefNz()
    {
        _ReadWriteBarrier();                // an atomic load
        long nCount = nUses;
        while (nCount != 0)
        {
            const long nOld = _InterlockedCompareExchange(&nUses, nCount + 1, nCount);
            if (nOld == nCount)
                return true;
            nCount = nOld;
        }
        return false;
    }
};

struct Object_1408B28E0
{
    char pad00[0x8];
    unsigned int nId;                       // 0x08
};

// A shared reference to an object; a copy is taken only while the object is still alive.
struct Handle_1408B28E0
{
    Object_1408B28E0* pObject;              // 0x00
    RefCount_00000001407D5F40* pRefCount;   // 0x08

    Handle_1408B28E0(const Handle_1408B28E0& t) : pObject(t.pObject), pRefCount(t.pRefCount)
    {
        if (pRefCount && !pRefCount->IncrefNz())
            pObject = nullptr;
    }
    __forceinline ~Handle_1408B28E0()
    {
        RefCount_00000001407D5F40* pCount = pRefCount;
        if (pCount && _InterlockedExchangeAdd(&pCount->nUses, -1) == 1)
        {
            pCount->Destroy();
            const long nLeft = _InterlockedExchangeAdd(&pCount->nWeaks, -1);
            if (nLeft - 1 == 0)
                pCount->DeleteThis();
        }
    }
};

union Tagged_1408B28E0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};

struct Handler_1408B28E0
{
    virtual void Destroy(int nFlags);
    virtual void Invoke(Handle_1408B28E0& tHandle, int& nValue);
};

// A callable kept inline or, with the tag bit set, on the heap.
struct Function_1408B28E0
{
    unsigned long long aWords[8];

    Handler_1408B28E0* Get()
    {
        return ((Tagged_1408B28E0*)this)->bHeap ? (Handler_1408B28E0*)(aWords[0] & ~1ull) : (Handler_1408B28E0*)this;
    }
    void operator()(Handle_1408B28E0& tHandle, int nValue) { Get()->Invoke(tHandle, nValue); }
};

struct Node_1408B28E0
{
    Node_1408B28E0* pNext;                  // 0x00
    unsigned int nKey;                      // 0x08
    Function_1408B28E0 tFunction;           // 0x10
};

struct Map_1408B28E0
{
    unsigned long long nBuckets;            // 0x00
    Node_1408B28E0** ppBuckets;             // 0x08

    Node_1408B28E0** FindLink(Node_1408B28E0** ppBuckets_, unsigned int nKey)
    {
        unsigned long long nHash = nKey;
        nHash ^= nHash >> 33;
        nHash *= 0xff51afd7ed558ccdull;
        nHash ^= nHash >> 33;
        nHash *= 0xc4ceb9fe1a85ec53ull;
        nHash ^= nHash >> 33;
        Node_1408B28E0** ppLink = &ppBuckets_[nHash & (nBuckets - 1)];
        for (Node_1408B28E0* pNode = *ppLink; pNode; pNode = pNode->pNext)
        {
            if (nKey == pNode->nKey)
                break;
            ppLink = &pNode->pNext;
        }
        return ppLink;
    }
    Function_1408B28E0* Find(unsigned int nKey)
    {
        Node_1408B28E0** pp = ppBuckets;
        if (!pp)
            return nullptr;
        Node_1408B28E0* pNode = *FindLink(pp, nKey);
        if (!pNode)
            return nullptr;
        return &pNode->tFunction;
    }

    void Dispatch(Handle_1408B28E0 tHandle, int nValue);
};

// Calls the handler registered for the object's id, if any, with a live reference to it and the value.
// 0x00000001408B28E0
void Map_1408B28E0::Dispatch(Handle_1408B28E0 tHandle, int nValue)
{
    Function_1408B28E0* pFunction = Find(tHandle.pObject->nId);
    if (pFunction && pFunction->Get())
    {
        Handle_1408B28E0 tCopy(tHandle);
        (*pFunction)(tCopy, nValue);
    }
}
