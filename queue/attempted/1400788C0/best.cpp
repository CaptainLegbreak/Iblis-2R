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
void sub_000000014005EF70(Tagged14005F1C0* pTagged);   // 0x000000014005EF70

struct Impl_1400788C0
{
    virtual void* Destroy(unsigned int nFlags) = 0;
};
extern void* g_000000014162C080[];   // 0x000000014162C080

// A callback slot: bit 0 set means a heap pointer, clear means the object lives in the slot.
struct Slot_1400788C0
{
    Tagged14005F1C0 tWord;                          // 0x00
    unsigned long long nStorage0;                   // 0x08
    unsigned long long nStorage1;                   // 0x10
    unsigned long long nStorage2;                   // 0x18
    unsigned long long nStorage3;                   // 0x20

    explicit Slot_1400788C0(int nStep)
    {
        tWord.nValue = (unsigned long long)g_000000014162C080;
        *(int*)&nStorage0 = nStep;
    }
    ~Slot_1400788C0()
    {
        Impl_1400788C0* pObject = tWord.bHeap ? (Impl_1400788C0*)(tWord.nValue & ~1ull) : (Impl_1400788C0*)this;
        if (pObject)
        {
            pObject->Destroy(0);
            sub_000000014005EF70(&tWord);
        }
    }
};
void sub_000000014007BF60(Slot_1400788C0* pTo, Slot_1400788C0* pFrom);   // 0x000000014007BF60

void sub_000000014007A460(int nId);   // 0x000000014007A460

struct Handle_1400788C0
{
    int nId;                                        // 0x00

    Handle_1400788C0() : nId(0) {}
    explicit Handle_1400788C0(int n) : nId(n) {}
    Handle_1400788C0(Handle_1400788C0&& t) : nId(t.nId) { t.nId = 0; }
    ~Handle_1400788C0() { sub_000000014007A460(nId); }
    Handle_1400788C0& operator=(Handle_1400788C0&& t)
    {
        const int n = t.nId;
        t.nId = 0;
        sub_000000014007A460(nId);
        nId = n;
        return *this;
    }
    __forceinline Handle_1400788C0 TakeNext();
    __forceinline void Append(Handle_1400788C0&& t);
};
struct Entry_1400788C0
{
    Slot_1400788C0 tSlot;                           // 0x00
    Handle_1400788C0 tNext;                         // 0x28
};
Entry_1400788C0* sub_000000014007A5A0(unsigned int nKey);   // 0x000000014007A5A0
// iblis: differs the value stored with the key, typed as this map holds it

__forceinline Handle_1400788C0 Handle_1400788C0::TakeNext()
{
    Handle_1400788C0 tRest;
    Entry_1400788C0* pEntry = sub_000000014007A5A0(nId);
    if (pEntry)
        tRest = static_cast<Handle_1400788C0&&>(pEntry->tNext);
    return tRest;
}
__forceinline void Handle_1400788C0::Append(Handle_1400788C0&& t)
{
    if (nId == 0)
    {
        *this = static_cast<Handle_1400788C0&&>(t);
        return;
    }
    Entry_1400788C0* pEntry = sub_000000014007A5A0(nId);
    while (pEntry->tNext.nId)
        pEntry = sub_000000014007A5A0(pEntry->tNext.nId);
    pEntry->tNext.nId = t.nId;
    t.nId = 0;
}

struct Node_1400788C0
{
    Node_1400788C0* pNext;                          // 0x00
    int nKey;                                       // 0x08
    Entry_1400788C0 tValue;                         // 0x10
};
struct InsertResult_14007BD30
{
    InsertResult_14007BD30(const InsertResult_14007BD30&);
    Node_1400788C0* pNode;                          // 0x00
    void* pBucket;                                  // 0x08
    void* pEnd;                                     // 0x10
    bool bInserted;                                 // 0x18
};
struct Iterator_1400788C0 { Node_1400788C0* pNode; void* pBucket; void* pEnd; __forceinline Iterator_1400788C0(const InsertResult_14007BD30& t) : pNode(t.pNode), pBucket(t.pBucket), pEnd(t.pEnd) {} };
struct EmplaceTag_1400788C0 { long long n; };
struct Map_14007BD30
{
    unsigned long long nBucketCount;                // 0x00
    void* ppBuckets;                                // 0x08
    unsigned long long nSize;                       // 0x10
    float fMaxLoadFactor;                           // 0x18
    unsigned long long nFree;                       // 0x20

    InsertResult_14007BD30 sub_000000014007BD30(unsigned int nUnused, const unsigned int& nKeyRef, unsigned long long n5);   // 0x000000014007BD30
};
Map_14007BD30* sub_000000014007A390();   // 0x000000014007A390

// non-original: stands in for inlined code with a small byte buffer that the compiler drops again.
__forceinline void DroppedBuffer_1400788C0(int n) { char aBuffer[16]; aBuffer[n & 15] = 0; }

static __forceinline Handle_1400788C0 Register_1400788C0(Slot_1400788C0&& tSlot)
{
    Map_14007BD30* pMap = sub_000000014007A390();
    
    unsigned long nBit;
    _BitScanForward64(&nBit, pMap->nFree);
    pMap->nFree &= ~(1ull << nBit);
    const unsigned int nId = nBit + 1;
    unsigned long long nNone; InsertResult_14007BD30 tResult = pMap->sub_000000014007BD30(nBit, nId, 0); Node_1400788C0* pNode = tResult.pNode;
    sub_000000014007BF60(&pNode->tValue.tSlot, &tSlot);
    return Handle_1400788C0(pNode->nKey);
}

static __forceinline Handle_1400788C0 Make_1400788C0(int nStep)
{
    return Register_1400788C0(Slot_1400788C0(nStep));
}
static __forceinline Handle_1400788C0 Make2_1400788C0(int nStep)
{
    Handle_1400788C0 t(Register_1400788C0(Slot_1400788C0(nStep)));
    Handle_1400788C0 t2(static_cast<Handle_1400788C0&&>(t));
    return Handle_1400788C0(static_cast<Handle_1400788C0&&>(t2));
}
static __forceinline Handle_1400788C0 Make3_1400788C0(int nStep)
{
    Handle_1400788C0 t;
    t = Make_1400788C0(nStep);
    return t;
}
struct Step_1400788C0
{
    void* pVtbl;                                    // 0x00
    int nStep;                                      // 0x08

    Handle_1400788C0 sub_00000001400788C0(Handle_1400788C0&& tIn);
};

// 0x00000001400788C0
Handle_1400788C0 Step_1400788C0::sub_00000001400788C0(Handle_1400788C0&& tIn)
{
    Handle_1400788C0 tOld(static_cast<Handle_1400788C0&&>(tIn));
    
    Handle_1400788C0 tNew(Make2_1400788C0(nStep));
    tNew.Append(tOld.TakeNext());
    return Handle_1400788C0(static_cast<Handle_1400788C0&&>(tNew));
}
