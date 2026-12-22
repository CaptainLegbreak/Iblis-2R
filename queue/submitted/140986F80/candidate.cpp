// Clears a large container object: four lists of tagged entries, four hash maps of buffers,
// a list of small-buffer objects, a pooled reference and a shared reference.
extern "C" long _InterlockedDecrement(long volatile* pAddend);
#pragma intrinsic(_InterlockedDecrement)
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)
// Holds one value; the original keeps the map iterator behind one more level of struct.
template <class T> struct OneMember { T v; };

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Registry_140A15F10;
void sub_0000000140A15F10(Registry_140A15F10* pThis, int nId, void* pPayload);   // 0x0000000140A15F10
extern char g_0000000141D0C9E8[];   // 0x0000000141D0C9E8

union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005F1C0(Tagged14005F1C0* pTagged);   // 0x000000014005F1C0

struct sub_000000014098C520Strc;
void sub_000000014098C520(sub_000000014098C520Strc* p);   // 0x000000014098C520

// An entry released to the registry under a kind.
struct Entry_140986F80
{
    void* pUnk00;
    void* pPayload;   // 0x08
};

struct EntryList_140986F80
{
    Entry_140986F80* pData;   // 0x00
    unsigned long long nCount;   // 0x08
    char pad10[0x28];

    __forceinline void Clear(int nKind)
    {
        Entry_140986F80* pEnd = pData + nCount;
        for (Entry_140986F80* p = pData; p != pEnd; ++p)
            sub_0000000140A15F10((Registry_140A15F10*)g_0000000141D0C9E8, nKind, p->pPayload);
        nCount = 0;
    }
};

// A buffer freed through the engine allocator unless the capacity is negative (borrowed storage).
struct Buffer_140986F80
{
    void** pData;               // 0x00
    long long nSize;           // 0x08
    long long nCapacity;       // 0x10
};

struct Node_140986F80
{
    Node_140986F80* pNext;   // 0x00
    void* pKey;   // 0x08
    Buffer_140986F80 tBuffer;   // 0x10
};

struct MapIter_140986F80
{
    Node_140986F80** ppBucket;
    Node_140986F80** ppEnd;
    Node_140986F80* pNode;

    MapIter_140986F80() : ppBucket(nullptr), ppEnd(nullptr), pNode(nullptr) {}
    __forceinline Node_140986F80& operator*() const { return *pNode; }
    __forceinline bool operator!=(const MapIter_140986F80& other) const { return pNode != other.pNode; }
    __forceinline MapIter_140986F80& operator++()
    {
        Next();
        return *this;
    }
    __forceinline void Next()
    {
        if (pNode != nullptr)
            pNode = pNode->pNext;
        if (pNode == nullptr)
            SkipEmpty();
    }
    __forceinline void SkipEmpty()
    {
        for (++ppBucket; ppBucket < ppEnd; ++ppBucket)
        {
            pNode = *ppBucket;
            if (pNode != nullptr)
                break;
        }
    }
};

struct Map_140986F80
{
    unsigned long long nBuckets;   // 0x00
    Node_140986F80** ppBuckets;      // 0x08
    unsigned long long nSize;      // 0x10
    char pad18[0x8];

    __forceinline MapIter_140986F80 Begin()
    {
        OneMember<MapIter_140986F80> it;
        it.v.ppBucket = ppBuckets;
        it.v.ppEnd = ppBuckets + nBuckets;
        it.v.pNode = *it.v.ppBucket;
        if (it.v.pNode == nullptr)
            it.v.SkipEmpty();
        return it.v;
    }

    __forceinline void ReleaseAll(int nKind)
    {
        if (ppBuckets == nullptr)
            return;
        for (MapIter_140986F80 it = Begin(); it != MapIter_140986F80(); ++it)
        {
            Buffer_140986F80& tBuffer = (*it).tBuffer;
            void** pEnd = tBuffer.pData + tBuffer.nSize;
            for (void** p = tBuffer.pData; p != pEnd; ++p)
                sub_0000000140A15F10((Registry_140A15F10*)g_0000000141D0C9E8, nKind, *p);
        }
    }

    __forceinline void Clear()
    {
        if (ppBuckets != nullptr)
        {
            for (unsigned long long nBucket = 0; nBucket < nBuckets; ++nBucket)
            {
                for (Node_140986F80* pNode = ppBuckets[nBucket]; pNode != nullptr; )
                {
                    Node_140986F80* pNext = pNode->pNext;
                    if (pNode->tBuffer.nCapacity >= 0)
                    {
                        void* pMemory = pNode->tBuffer.pData;
                        sub_0000000140BB4BD0()->Free(pMemory);
                        pNode->tBuffer.pData = nullptr;
                    }
                    sub_0000000140BB4BD0()->Free(pNode);
                    pNode = pNext;
                }
                ppBuckets[nBucket] = nullptr;
            }
        }
        nSize = 0;
    }
};

struct IObject_140986F80
{
    virtual void Destroy(int nFlags);
};

// A small-buffer object: stored inline, or on the heap with bit 0 of the first word set.
struct Slot_140986F80
{
    void* pUnk00;
    Tagged14005F1C0 tObject;   // 0x08
    char pad10[0x20];
};

struct RefCount_140986F80
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    long volatile nUses;   // 0x08
    long volatile nWeaks;  // 0x0C

    __forceinline void DecWeak()
    {
        long nLeft = _InterlockedExchangeAdd(&nWeaks, -1);
        if (nLeft - 1 == 0)
            DeleteThis();
    }
    __forceinline void DecRef()
    {
        if (_InterlockedExchangeAdd(&nUses, -1) == 1)
        {
            Destroy();
            DecWeak();
        }
    }
};

struct SharedRef_140986F80
{
    void* pObject;
    RefCount_140986F80* pCount;

    __forceinline void Reset()
    {
        RefCount_140986F80* pOld = pCount;
        pObject = nullptr;
        pCount = nullptr;
        if (pOld != nullptr)
            pOld->DecRef();
    }
};

__forceinline void ReleasePooled_140986F80(sub_000000014098C520Strc*& pPooled)
{
    if (pPooled != nullptr)
    {
        sub_000000014098C520(pPooled);
        pPooled = nullptr;
    }
}

struct Owner_140986F80
{
    void* pUnk00;                            // 0x00
    char pad08[0x10];
    sub_000000014098C520Strc* pPooled;       // 0x18
    SharedRef_140986F80 tShared;             // 0x20
    Slot_140986F80* pSlots;                  // 0x30
    unsigned long long nSlots;               // 0x38
    char pad40[0xC8];
    EntryList_140986F80 aLists[4];           // 0x108
    Map_140986F80 tMapC;                     // 0x1E8
    Map_140986F80 tMapD;                     // 0x208
    Map_140986F80 tMapA;                     // 0x228
    Map_140986F80 tMapB;                     // 0x248
};

// 0x0000000140986F80
void sub_0000000140986F80(Owner_140986F80* pThis)
{
    pThis->aLists[0].Clear(0xB);
    pThis->aLists[1].Clear(0xB);
    pThis->aLists[2].Clear(0xB);
    pThis->aLists[3].Clear(0xB);
    pThis->tMapA.ReleaseAll(2);
    pThis->tMapA.Clear();
    pThis->tMapB.ReleaseAll(0x13);
    pThis->tMapB.Clear();
    pThis->tMapC.ReleaseAll(0x19);
    pThis->tMapC.Clear();
    pThis->tMapD.ReleaseAll(0x14);
    pThis->tMapD.Clear();
    Slot_140986F80* pSlotsEnd = pThis->pSlots + pThis->nSlots;
    for (Slot_140986F80* p = pThis->pSlots; p != pSlotsEnd; ++p)
    {
        IObject_140986F80* pObject = p->tObject.bHeap ? (IObject_140986F80*)(p->tObject.nValue & ~1ull) : (IObject_140986F80*)&p->tObject;
        if (pObject != nullptr)
        {
            pObject->Destroy(0);
            sub_000000014005F1C0(&p->tObject);
        }
    }
    pThis->nSlots = 0;
    ReleasePooled_140986F80(pThis->pPooled);
    pThis->tShared.Reset();
    pThis->pUnk00 = nullptr;
}
