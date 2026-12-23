// Runs a stored step of a callback chain: registers a new callback that carries the step's number, appends what was
// waiting behind the handle that comes in, and returns the new handle.
extern "C" unsigned char _BitScanForward64(unsigned long* pIndex, unsigned long long nMask);
extern "C" unsigned char _bittestandreset64(long long*, long long);
#pragma intrinsic(_bittestandreset64)
#pragma intrinsic(_BitScanForward64)

union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005F1C0(Tagged14005F1C0* pTagged);   // 0x000000014005F1C0

struct Impl_140087710
{
    virtual void* Destroy(unsigned int nFlags) = 0;
};
extern void* g_0000000141718868[];   // 0x0000000141718868

// A callback slot: bit 0 set means a heap pointer, clear means the object lives in the slot.
struct Slot_140087710
{
    Tagged14005F1C0 tWord;                          // 0x00
    unsigned long long nStorage0;                   // 0x08
    unsigned long long nStorage1;                   // 0x10
    unsigned long long nStorage2;                   // 0x18
    unsigned long long nStorage3;                   // 0x20

    explicit Slot_140087710(int nStep)
    {
        tWord.nValue = (unsigned long long)g_0000000141718868;
        *(int*)&nStorage0 = nStep;
    }
    ~Slot_140087710()
    {
        Impl_140087710* pObject = tWord.bHeap ? (Impl_140087710*)(tWord.nValue & ~1ull) : (Impl_140087710*)this;
        if (pObject)
        {
            pObject->Destroy(0);
            sub_000000014005F1C0(&tWord);
        }
    }
};
void sub_000000014008B000(Slot_140087710* pTo, Slot_140087710* pFrom);   // 0x000000014008B000

void sub_00000001400892B0(int nId);   // 0x00000001400892B0

struct Handle_140087710
{
    int nId;                                        // 0x00

    Handle_140087710() : nId(0) {}
    explicit Handle_140087710(int n) : nId(n) {}
    Handle_140087710(Handle_140087710&& t) : nId(t.nId) { t.nId = 0; }
    ~Handle_140087710() { sub_00000001400892B0(nId); }
    Handle_140087710& operator=(Handle_140087710&& t)
    {
        const int n = t.nId;
        t.nId = 0;
        sub_00000001400892B0(nId);
        nId = n;
        return *this;
    }
    __forceinline Handle_140087710 TakeNext();
    __forceinline void Append(Handle_140087710&& t);
};
struct Entry_140087710
{
    Slot_140087710 tSlot;                           // 0x00
    Handle_140087710 tNext;                         // 0x28
};
Entry_140087710* sub_00000001400893F0(unsigned int nKey);   // 0x00000001400893F0
// iblis: differs the value stored with the key, typed as this map holds it

__forceinline Handle_140087710 Handle_140087710::TakeNext()
{
    Handle_140087710 tRest;
    Entry_140087710* pEntry = sub_00000001400893F0(nId);
    if (pEntry)
        tRest = static_cast<Handle_140087710&&>(pEntry->tNext);
    return tRest;
}
__forceinline void Handle_140087710::Append(Handle_140087710&& t)
{
    if (nId == 0)
    {
        *this = static_cast<Handle_140087710&&>(t);
        return;
    }
    Entry_140087710* pEntry = sub_00000001400893F0(nId);
    while (pEntry->tNext.nId)
        pEntry = sub_00000001400893F0(pEntry->tNext.nId);
    pEntry->tNext.nId = t.nId;
    t.nId = 0;
}

struct Node_140087710
{
    Node_140087710* pNext;                          // 0x00
    int nKey;                                       // 0x08
    Entry_140087710 tValue;                         // 0x10
};
struct InsertResult_14008ADD0
{
    InsertResult_14008ADD0(const InsertResult_14008ADD0&);
    Node_140087710* pNode;                          // 0x00
    void* pBucket;                                  // 0x08
    void* pEnd;                                     // 0x10
    bool bInserted;                                 // 0x18
};
struct Iterator_140087710 { Node_140087710* pNode; void* pBucket; void* pEnd; __forceinline Iterator_140087710(const InsertResult_14008ADD0& t) : pNode(t.pNode), pBucket(t.pBucket), pEnd(t.pEnd) {} };
struct EmplaceTag_140087710 { long long n; };
struct Map_14008ADD0
{
    unsigned long long nBucketCount;                // 0x00
    void* ppBuckets;                                // 0x08
    unsigned long long nSize;                       // 0x10
    float fMaxLoadFactor;                           // 0x18
    unsigned long long nFree;                       // 0x20

    InsertResult_14008ADD0 sub_000000014008ADD0(unsigned int nUnused, const unsigned int& nKeyRef, unsigned long long n5);   // 0x000000014008ADD0
};
Map_14008ADD0* sub_00000001400891E0();   // 0x00000001400891E0

// non-original: stands in for inlined code with a small byte buffer that the compiler drops again.
__forceinline void DroppedBuffer_140087710(int n) { char aBuffer[16]; aBuffer[n & 15] = 0; }

static __forceinline Handle_140087710 Register_140087710(Slot_140087710&& tSlot)
{
    Map_14008ADD0* pMap = sub_00000001400891E0();
    
    unsigned long nBit;
    _BitScanForward64(&nBit, pMap->nFree);
    pMap->nFree &= ~(1ull << nBit);
    const unsigned int nId = nBit + 1;
    unsigned long long nNone; InsertResult_14008ADD0 tResult = pMap->sub_000000014008ADD0(nBit, nId, 0); Node_140087710* pNode = tResult.pNode;
    sub_000000014008B000(&pNode->tValue.tSlot, &tSlot);
    return Handle_140087710(pNode->nKey);
}

static __forceinline Handle_140087710 Make_140087710(int nStep)
{
    return Register_140087710(Slot_140087710(nStep));
}
static __forceinline Handle_140087710 Make2_140087710(int nStep)
{
    Handle_140087710 t(Register_140087710(Slot_140087710(nStep)));
    Handle_140087710 t2(static_cast<Handle_140087710&&>(t));
    return Handle_140087710(static_cast<Handle_140087710&&>(t2));
}
static __forceinline Handle_140087710 Make3_140087710(int nStep)
{
    Handle_140087710 t;
    t = Make_140087710(nStep);
    return t;
}
struct Step_140087710
{
    void* pVtbl;                                    // 0x00
    int nStep;                                      // 0x08

    Handle_140087710 sub_0000000140087710(Handle_140087710&& tIn);
};

// 0x0000000140087710
Handle_140087710 Step_140087710::sub_0000000140087710(Handle_140087710&& tIn)
{
    Handle_140087710 tOld(static_cast<Handle_140087710&&>(tIn));
    
    Handle_140087710 tNew(Make2_140087710(nStep));
    tNew.Append(tOld.TakeNext());
    return Handle_140087710(static_cast<Handle_140087710&&>(tNew));
}
