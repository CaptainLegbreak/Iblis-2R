// Destroys ten callables held in a row, last first.
union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005F1C0(Tagged14005F1C0* pTagged);   // 0x000000014005F1C0

struct Handler_1407D6BD0
{
    virtual void Destroy(int nFlags);
};

struct Function_1407D6BD0
{
    unsigned long long nTag;                // 0x00
    void* aCapture[4];                      // 0x08

    __forceinline ~Function_1407D6BD0()
    {
        Handler_1407D6BD0* pHandler = (*(const unsigned char*)&nTag & 1) ? (Handler_1407D6BD0*)(nTag & ~1ULL) : (Handler_1407D6BD0*)this;
        if (pHandler)
        {
            pHandler->Destroy(0);
            sub_000000014005F1C0((Tagged14005F1C0*)this);
        }
    }
};

struct Callbacks_1407D6BD0
{
    Function_1407D6BD0 tCallback0;         // 0x0
    Function_1407D6BD0 tCallback1;         // 0x28
    Function_1407D6BD0 tCallback2;         // 0x50
    Function_1407D6BD0 tCallback3;         // 0x78
    Function_1407D6BD0 tCallback4;         // 0xA0
    Function_1407D6BD0 tCallback5;         // 0xC8
    Function_1407D6BD0 tCallback6;         // 0xF0
    Function_1407D6BD0 tCallback7;         // 0x118
    Function_1407D6BD0 tCallback8;         // 0x140
    Function_1407D6BD0 tCallback9;         // 0x168

    ~Callbacks_1407D6BD0();   // 0x00000001407D6BD0
};

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
struct Registry_140C062C0;
Registry_140C062C0* sub_0000000140C062C0();   // 0x0000000140C062C0
void sub_0000000140C07240(Registry_140C062C0* pRegistry);   // 0x0000000140C07240
void sub_0000000140BD1C10(const char* szCategory, int nLevel, const char* szFunction, int nLine, const char* szFormat, ...);   // 0x0000000140BD1C10
struct Node_140C026F0
{
    Node_140C026F0* pNext;                  // 0x00
    int nKey;                               // 0x08
    Callbacks_1407D6BD0 tValue;             // 0x10
};
struct Table_140C026F0
{
    unsigned long long nBucketCount;        // 0x00
    Node_140C026F0** ppBuckets;             // 0x08
    unsigned long long nSize;               // 0x10
};
extern char g_0000000141D0B238[];   // 0x0000000141D0B238
extern int g_0000000141DEB41C;   // 0x0000000141DEB41C

static __forceinline unsigned long long HashKey(long long nKey)
{
    unsigned long long h = nKey;
    h = (h ^ (h >> 33)) * 0xFF51AFD7ED558CCDull;
    h = (h ^ (h >> 33)) * 0xC4CEB9FE1A85EC53ull;
    return h ^ (h >> 33);
}
struct Iterator_140C026F0
{
    Node_140C026F0* pNode;
    Node_140C026F0** ppBucket;
};
__forceinline Iterator_140C026F0 Find(Table_140C026F0* pTable, int nKey)
{
    if (!pTable->ppBuckets)
        return Iterator_140C026F0{ nullptr, nullptr };
    Node_140C026F0** ppBucket = &pTable->ppBuckets[HashKey(nKey) & (pTable->nBucketCount - 1)];
    Node_140C026F0** ppLink = ppBucket;
    for (Node_140C026F0* p = pTable->ppBuckets[HashKey(nKey) & (pTable->nBucketCount - 1)]; p; p = p->pNext)
    {
        if (nKey == p->nKey)
            break;
        ppLink = &p->pNext;
    }
    return Iterator_140C026F0{ *ppLink, ppBucket };
}
__forceinline void Erase(Table_140C026F0* pTable, Iterator_140C026F0 tWhere)
{
    Node_140C026F0** ppLink = tWhere.ppBucket;
    for (Node_140C026F0* p = *ppLink; p; )
    {
        Node_140C026F0* pNext = p->pNext;
        if (p == tWhere.pNode)
        {
            p->tValue.~Callbacks_1407D6BD0();
            sub_0000000140BB4BD0()->Free(p);
            *ppLink = pNext;
            --pTable->nSize;
            return;
        }
        ppLink = &p->pNext;
        p = pNext;
    }
}

// Drops the friends callbacks registered under the current handle, or says that there were none.
// 0x0000000140C026F0
void sub_0000000140C026F0()
{
    const int nHandle = g_0000000141DEB41C;
    if (nHandle > 0)
    {
        Iterator_140C026F0 tWhere = Find((Table_140C026F0*)g_0000000141D0B238, nHandle);
        if (tWhere.pNode)
            Erase((Table_140C026F0*)g_0000000141D0B238, tWhere);
        else
            sub_0000000140BD1C10("PlatformServices", 4, "<>", 0, "FriendsCallbacks at handle %d weren't found and could not be unregistered.", nHandle);
    }
    sub_0000000140C07240(sub_0000000140C062C0());
}
