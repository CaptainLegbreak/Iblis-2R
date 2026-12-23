struct IAllocator
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct DefaultAllocator
{
    const void* pVtbl;
};
extern const char g_0000000141788AB8[];   // 0x0000000141788AB8
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141F2E6B8
extern IAllocator* g_pAllocator;   // 0x0000000141F2E780
struct IAllocator_00000001415B6610;
extern IAllocator_00000001415B6610 g_0000000141A87F18;   // 0x0000000141A87F18

// The default allocator, which is installed on first use.
inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_0000000141788AB8;
        g_pAllocator = (IAllocator*)&g_DefaultAllocator;
    }
    return g_pAllocator;
}
inline void* operator new(unsigned long long nSize, int nAlignment) noexcept { return GetAllocator()->Alloc(nSize, nAlignment); }

struct Buffer_1406577E0;
void sub_00000001406577E0(Buffer_1406577E0* pBuffer, const void* pSource, unsigned long long nSize);   // 0x00000001406577E0
// The bytes of one component.
struct Buffer_1401ED710
{
    unsigned long long n00;                 // 0x00
    unsigned long long n08;                 // 0x08
    void* pData;                            // 0x10
    bool bDefault;                          // 0x18

    Buffer_1401ED710() : n00(0), n08(0), pData(nullptr), bDefault(true) {}
    ~Buffer_1401ED710()
    {
        // the allocator is declared opaque so the virtual call is not devirtualized
        if (pData)
            reinterpret_cast<IAllocator*>((char*)&g_0000000141A87F18)->Free(pData);
    }
    void Set(const void* pSource, unsigned long long nSize)
    {
        bDefault = false;
        sub_00000001406577E0((Buffer_1406577E0*)this, pSource, nSize);
    }
};
struct Object_1400F9010;
// Owns its object.
struct Owned_1400F9010
{
    Object_1400F9010* p;

    explicit Owned_1400F9010(void* pObject) : p((Object_1400F9010*)pObject) {}
    ~Owned_1400F9010()
    {
        Buffer_1401ED710* pBuffer = (Buffer_1401ED710*)p;
        if (pBuffer)
        {
            pBuffer->~Buffer_1401ED710();
            GetAllocator()->Free(pBuffer);
        }
    }
};
struct Node_1401ED710
{
    Node_1401ED710* pNext;                   // 0x00
    unsigned long long nKey;                // 0x08
    Owned_1400F9010 tValue;                 // 0x10
};
struct Iterator_1401ED710
{
    Node_1401ED710* pNode;                   // 0x00
    Node_1401ED710** ppBucket;               // 0x08
    Node_1401ED710** ppEnd;                  // 0x10

    Iterator_1401ED710(Node_1401ED710* node, Node_1401ED710** bucket, Node_1401ED710** end)
    {
        pNode = node;
        ppEnd = end;
        ppBucket = bucket;
    }
};
struct InsertResult_1400F9010
{
    Node_1401ED710* pNode;                   // 0x00
    Node_1401ED710** ppBucket;               // 0x08
    Node_1401ED710** ppEnd;                  // 0x10
    bool bInserted;                         // 0x18
};
struct IdObjectMap_1400F9010
{
    unsigned long long nBucketCount;        // 0x00
    Node_1401ED710** ppBuckets;              // 0x08
    unsigned long long nSize;               // 0x10
    float fMaxLoadFactor;                   // 0x18

    // non-original: stands for what the original build knew about this function: it leaves the memory of its callers alone.
    __declspec(noalias) InsertResult_1400F9010 Emplace(const unsigned long long& key, Owned_1400F9010&& value);   // 0x00000001400F9010
    Iterator_1401ED710 Find(const unsigned long long& key)
    {
        const unsigned long long nBuckets = nBucketCount;
        Node_1401ED710** const ppFirst = ppBuckets;
        if (!ppFirst)
            return Iterator_1401ED710(nullptr, ppFirst + nBuckets, ppBuckets);
        unsigned long long nKey = key;
        unsigned long long nHash = nKey;
        nHash = (nHash ^ (nHash >> 33)) * 0xFF51AFD7ED558CCDull;
        nHash = (nHash ^ (nHash >> 33)) * 0xC4CEB9FE1A85EC53ull;
        nHash = nHash ^ (nHash >> 33);
        const unsigned long long nIndex = nHash & (nBuckets - 1);
        Node_1401ED710** ppSlot = &ppFirst[nIndex];
        for (Node_1401ED710* pNode = *ppSlot; pNode && nKey != pNode->nKey; pNode = pNode->pNext)
            ppSlot = &pNode->pNext;
        // the found node goes through a small struct, which keeps it in its own register
        struct Found { Node_1401ED710* v; } tFound;
        tFound.v = *ppSlot;
        return Iterator_1401ED710(tFound.v, ppFirst + (tFound.v ? nIndex : nBuckets), ppBuckets + nBuckets);
    }
};

// non-original: an unread argument that the image still stores.
struct Unread_1401ED710
{
    unsigned long long n;
};
// Sets the bytes of one component, whose type is known by the number below, and adds it when it is missing.
// 0x00000001401ED710
void sub_00000001401ED710(IdObjectMap_1400F9010& tMap, Unread_1401ED710 tUnread, const void* pSource)
{
    Unread_1401ED710 tCopy = tUnread;
    const unsigned long long nKey = 0xB412003129E211EDull;
    Iterator_1401ED710 it = tMap.Find(nKey);
    if (!it.pNode)
    {
        tMap.Emplace(nKey, Owned_1400F9010(new (16) Buffer_1401ED710()));
        it = tMap.Find(nKey);
    }
    Buffer_1401ED710* pBuffer = (Buffer_1401ED710*)it.pNode->tValue.p;
    pBuffer->Set(pSource, 0x1C);
}
