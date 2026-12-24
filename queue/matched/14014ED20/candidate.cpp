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
extern const char g_000000014169B820[];   // 0x000000014169B820
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141E3F448
extern IAllocator* g_pAllocator;   // 0x0000000141E3F510
struct IAllocator_0000000141527E90;
extern IAllocator_0000000141527E90 g_0000000141998D18;   // 0x0000000141998D18

// The default allocator, which is installed on first use.
inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_000000014169B820;
        g_pAllocator = (IAllocator*)&g_DefaultAllocator;
    }
    return g_pAllocator;
}
inline void* operator new(unsigned long long nSize, int nAlignment) noexcept { return GetAllocator()->Alloc(nSize, nAlignment); }

struct Buffer_1405E7EA0;
void sub_00000001405E7EA0(Buffer_1405E7EA0* pBuffer, const void* pSource, unsigned long long nSize);   // 0x00000001405E7EA0
// The bytes of one component.
struct Buffer_14014ED20
{
    unsigned long long n00;                 // 0x00
    unsigned long long n08;                 // 0x08
    void* pData;                            // 0x10
    bool bDefault;                          // 0x18

    Buffer_14014ED20() : n00(0), n08(0), pData(nullptr), bDefault(true) {}
    ~Buffer_14014ED20()
    {
        // the allocator is declared opaque so the virtual call is not devirtualized
        if (pData)
            reinterpret_cast<IAllocator*>((char*)&g_0000000141998D18)->Free(pData);
    }
    void Set(const void* pSource, unsigned long long nSize)
    {
        bDefault = false;
        sub_00000001405E7EA0((Buffer_1405E7EA0*)this, pSource, nSize);
    }
};
struct Object_1400DD120;
// Owns its object.
struct Owned_1400DD120
{
    Object_1400DD120* p;

    explicit Owned_1400DD120(void* pObject) : p((Object_1400DD120*)pObject) {}
    ~Owned_1400DD120()
    {
        Buffer_14014ED20* pBuffer = (Buffer_14014ED20*)p;
        if (pBuffer)
        {
            pBuffer->~Buffer_14014ED20();
            GetAllocator()->Free(pBuffer);
        }
    }
};
struct Node_14014ED20
{
    Node_14014ED20* pNext;                   // 0x00
    unsigned long long nKey;                // 0x08
    Owned_1400DD120 tValue;                 // 0x10
};
struct Iterator_14014ED20
{
    Node_14014ED20* pNode;                   // 0x00
    Node_14014ED20** ppBucket;               // 0x08
    Node_14014ED20** ppEnd;                  // 0x10

    Iterator_14014ED20(Node_14014ED20* node, Node_14014ED20** bucket, Node_14014ED20** end)
    {
        pNode = node;
        ppEnd = end;
        ppBucket = bucket;
    }
};
struct InsertResult_1400DD120
{
    Node_14014ED20* pNode;                   // 0x00
    Node_14014ED20** ppBucket;               // 0x08
    Node_14014ED20** ppEnd;                  // 0x10
    bool bInserted;                         // 0x18
};
struct IdObjectMap_1400DD120
{
    unsigned long long nBucketCount;        // 0x00
    Node_14014ED20** ppBuckets;              // 0x08
    unsigned long long nSize;               // 0x10
    float fMaxLoadFactor;                   // 0x18

    // non-original: stands for what the original build knew about this function: it leaves the memory of its callers alone.
    __declspec(noalias) InsertResult_1400DD120 Emplace(const unsigned long long& key, Owned_1400DD120&& value);   // 0x00000001400DD120
    Iterator_14014ED20 Find(const unsigned long long& key)
    {
        const unsigned long long nBuckets = nBucketCount;
        Node_14014ED20** const ppFirst = ppBuckets;
        if (!ppFirst)
            return Iterator_14014ED20(nullptr, ppFirst + nBuckets, ppBuckets);
        unsigned long long nKey = key;
        unsigned long long nHash = nKey;
        nHash = (nHash ^ (nHash >> 33)) * 0xFF51AFD7ED558CCDull;
        nHash = (nHash ^ (nHash >> 33)) * 0xC4CEB9FE1A85EC53ull;
        nHash = nHash ^ (nHash >> 33);
        const unsigned long long nIndex = nHash & (nBuckets - 1);
        Node_14014ED20** ppSlot = &ppFirst[nIndex];
        for (Node_14014ED20* pNode = *ppSlot; pNode && nKey != pNode->nKey; pNode = pNode->pNext)
            ppSlot = &pNode->pNext;
        // the found node goes through a small struct, which keeps it in its own register
        struct Found { Node_14014ED20* v; } tFound;
        tFound.v = *ppSlot;
        return Iterator_14014ED20(tFound.v, ppFirst + (tFound.v ? nIndex : nBuckets), ppBuckets + nBuckets);
    }
};

// non-original: an unread argument that the image still stores.
struct Unread_14014ED20
{
    unsigned long long n;
};
// Sets the bytes of one component, whose type is known by the number below, and adds it when it is missing.
// 0x000000014014ED20
void sub_000000014014ED20(IdObjectMap_1400DD120& tMap, Unread_14014ED20 tUnread, const void* pSource)
{
    Unread_14014ED20 tCopy = tUnread;
    const unsigned long long nKey = 0x825996A80BE4B12Eull;
    Iterator_14014ED20 it = tMap.Find(nKey);
    if (!it.pNode)
    {
        tMap.Emplace(nKey, Owned_1400DD120(new (16) Buffer_14014ED20()));
        it = tMap.Find(nKey);
    }
    Buffer_14014ED20* pBuffer = (Buffer_14014ED20*)it.pNode->tValue.p;
    pBuffer->Set(pSource, 8);
}
