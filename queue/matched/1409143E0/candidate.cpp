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
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Registry_1409A3300;
void sub_00000001409A3300(Registry_1409A3300* pThis, int nId, void* pPayload);   // 0x00000001409A3300
extern Registry_1409A3300 g_0000000141C1D818;   // 0x0000000141C1D818

union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005EF70(Tagged14005F1C0* pTagged);   // 0x000000014005EF70

struct sub_0000000140919980Strc;
void sub_0000000140919980(sub_0000000140919980Strc* p);   // 0x0000000140919980

// An entry released to the registry under a kind.
struct Entry_1409143E0
{
    void* pUnk00;
    void* pPayload;   // 0x08
};

struct EntryList_1409143E0
{
    Entry_1409143E0* pData;   // 0x00
    unsigned long long nCount;   // 0x08
    char pad10[0x28];

    __forceinline void Clear(int nKind)
    {
        Entry_1409143E0* pEnd = pData + nCount;
        for (Entry_1409143E0* p = pData; p != pEnd; ++p)
            sub_00000001409A3300(&g_0000000141C1D818, nKind, p->pPayload);
        nCount = 0;
    }
};

// A buffer freed through the engine allocator unless the capacity is negative (borrowed storage).
struct Buffer_1409143E0
{
    void** pData;               // 0x00
    long long nSize;           // 0x08
    long long nCapacity;       // 0x10
};

struct Node_1409143E0
{
    Node_1409143E0* pNext;   // 0x00
    void* pKey;   // 0x08
    Buffer_1409143E0 tBuffer;   // 0x10
};

struct MapIter_1409143E0
{
    Node_1409143E0** ppBucket;
    Node_1409143E0** ppEnd;
    Node_1409143E0* pNode;

    MapIter_1409143E0() : ppBucket(nullptr), ppEnd(nullptr), pNode(nullptr) {}
    __forceinline Node_1409143E0& operator*() const { return *pNode; }
    __forceinline bool operator!=(const MapIter_1409143E0& other) const { return pNode != other.pNode; }
    __forceinline MapIter_1409143E0& operator++()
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

struct Map_1409143E0
{
    unsigned long long nBuckets;   // 0x00
    Node_1409143E0** ppBuckets;      // 0x08
    unsigned long long nSize;      // 0x10
    char pad18[0x8];

    __forceinline MapIter_1409143E0 Begin()
    {
        OneMember<MapIter_1409143E0> it;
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
        for (MapIter_1409143E0 it = Begin(); it != MapIter_1409143E0(); ++it)
        {
            Buffer_1409143E0& tBuffer = (*it).tBuffer;
            void** pEnd = tBuffer.pData + tBuffer.nSize;
            for (void** p = tBuffer.pData; p != pEnd; ++p)
                sub_00000001409A3300(&g_0000000141C1D818, nKind, *p);
        }
    }

    __forceinline void Clear()
    {
        if (ppBuckets != nullptr)
        {
            for (unsigned long long nBucket = 0; nBucket < nBuckets; ++nBucket)
            {
                for (Node_1409143E0* pNode = ppBuckets[nBucket]; pNode != nullptr; )
                {
                    Node_1409143E0* pNext = pNode->pNext;
                    if (pNode->tBuffer.nCapacity >= 0)
                    {
                        void* pMemory = pNode->tBuffer.pData;
                        sub_0000000140B3AC60()->Free(pMemory);
                        pNode->tBuffer.pData = nullptr;
                    }
                    sub_0000000140B3AC60()->Free(pNode);
                    pNode = pNext;
                }
                ppBuckets[nBucket] = nullptr;
            }
        }
        nSize = 0;
    }
};

struct IObject_1409143E0
{
    virtual void Destroy(int nFlags);
};

// A small-buffer object: stored inline, or on the heap with bit 0 of the first word set.
struct Slot_1409143E0
{
    void* pUnk00;
    Tagged14005F1C0 tObject;   // 0x08
    char pad10[0x20];
};

struct RefCount_1409143E0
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

struct SharedRef_1409143E0
{
    void* pObject;
    RefCount_1409143E0* pCount;

    __forceinline void Reset()
    {
        RefCount_1409143E0* pOld = pCount;
        pObject = nullptr;
        pCount = nullptr;
        if (pOld != nullptr)
            pOld->DecRef();
    }
};

__forceinline void ReleasePooled_1409143E0(sub_0000000140919980Strc*& pPooled)
{
    if (pPooled != nullptr)
    {
        sub_0000000140919980(pPooled);
        pPooled = nullptr;
    }
}

struct Owner_1409143E0
{
    void* pUnk00;                            // 0x00
    char pad08[0x10];
    sub_0000000140919980Strc* pPooled;       // 0x18
    SharedRef_1409143E0 tShared;             // 0x20
    Slot_1409143E0* pSlots;                  // 0x30
    unsigned long long nSlots;               // 0x38
    char pad40[0xC8];
    EntryList_1409143E0 aLists[4];           // 0x108
    Map_1409143E0 tMapC;                     // 0x1E8
    Map_1409143E0 tMapD;                     // 0x208
    Map_1409143E0 tMapA;                     // 0x228
    Map_1409143E0 tMapB;                     // 0x248
};

// 0x00000001409143E0
void sub_00000001409143E0(Owner_1409143E0* pThis)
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
    Slot_1409143E0* pSlotsEnd = pThis->pSlots + pThis->nSlots;
    for (Slot_1409143E0* p = pThis->pSlots; p != pSlotsEnd; ++p)
    {
        IObject_1409143E0* pObject = p->tObject.bHeap ? (IObject_1409143E0*)(p->tObject.nValue & ~1ull) : (IObject_1409143E0*)&p->tObject;
        if (pObject != nullptr)
        {
            pObject->Destroy(0);
            sub_000000014005EF70(&p->tObject);
        }
    }
    pThis->nSlots = 0;
    ReleasePooled_1409143E0(pThis->pPooled);
    pThis->tShared.Reset();
    pThis->pUnk00 = nullptr;
}
