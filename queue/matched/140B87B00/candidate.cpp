// Destroys ten callables held in a row, last first.
union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005EF70(Tagged14005F1C0* pTagged);   // 0x000000014005EF70

struct Handler_140765AB0
{
    virtual void Destroy(int nFlags);
};

struct Function_140765AB0
{
    unsigned long long nTag;                // 0x00
    void* aCapture[4];                      // 0x08

    __forceinline ~Function_140765AB0()
    {
        Handler_140765AB0* pHandler = (*(const unsigned char*)&nTag & 1) ? (Handler_140765AB0*)(nTag & ~1ULL) : (Handler_140765AB0*)this;
        if (pHandler)
        {
            pHandler->Destroy(0);
            sub_000000014005EF70((Tagged14005F1C0*)this);
        }
    }
};

struct Callbacks_140765AB0
{
    Function_140765AB0 tCallback0;         // 0x0
    Function_140765AB0 tCallback1;         // 0x28
    Function_140765AB0 tCallback2;         // 0x50
    Function_140765AB0 tCallback3;         // 0x78
    Function_140765AB0 tCallback4;         // 0xA0
    Function_140765AB0 tCallback5;         // 0xC8
    Function_140765AB0 tCallback6;         // 0xF0
    Function_140765AB0 tCallback7;         // 0x118
    Function_140765AB0 tCallback8;         // 0x140
    Function_140765AB0 tCallback9;         // 0x168

    ~Callbacks_140765AB0();   // 0x0000000140765AB0
};

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
struct Registry_140B8B7B0;
Registry_140B8B7B0* sub_0000000140B8B7B0();   // 0x0000000140B8B7B0
void sub_0000000140B8C700(Registry_140B8B7B0* pRegistry);   // 0x0000000140B8C700
void sub_0000000140B57020(const char* szCategory, int nLevel, const char* szFunction, int nLine, const char* szFormat, ...);   // 0x0000000140B57020
struct Node_140B87B00
{
    Node_140B87B00* pNext;                  // 0x00
    int nKey;                               // 0x08
    Callbacks_140765AB0 tValue;             // 0x10
};
struct Table_140B87B00
{
    unsigned long long nBucketCount;        // 0x00
    Node_140B87B00** ppBuckets;             // 0x08
    unsigned long long nSize;               // 0x10
};
extern char g_0000000141C1C018[];   // 0x0000000141C1C018
extern int g_0000000141CFC610;   // 0x0000000141CFC610

static __forceinline unsigned long long HashKey(long long nKey)
{
    unsigned long long h = nKey;
    h = (h ^ (h >> 33)) * 0xFF51AFD7ED558CCDull;
    h = (h ^ (h >> 33)) * 0xC4CEB9FE1A85EC53ull;
    return h ^ (h >> 33);
}
struct Iterator_140B87B00
{
    Node_140B87B00* pNode;
    Node_140B87B00** ppBucket;
};
__forceinline Iterator_140B87B00 Find(Table_140B87B00* pTable, int nKey)
{
    if (!pTable->ppBuckets)
        return Iterator_140B87B00{ nullptr, nullptr };
    Node_140B87B00** ppBucket = &pTable->ppBuckets[HashKey(nKey) & (pTable->nBucketCount - 1)];
    Node_140B87B00** ppLink = ppBucket;
    for (Node_140B87B00* p = pTable->ppBuckets[HashKey(nKey) & (pTable->nBucketCount - 1)]; p; p = p->pNext)
    {
        if (nKey == p->nKey)
            break;
        ppLink = &p->pNext;
    }
    return Iterator_140B87B00{ *ppLink, ppBucket };
}
__forceinline void Erase(Table_140B87B00* pTable, Iterator_140B87B00 tWhere)
{
    Node_140B87B00** ppLink = tWhere.ppBucket;
    for (Node_140B87B00* p = *ppLink; p; )
    {
        Node_140B87B00* pNext = p->pNext;
        if (p == tWhere.pNode)
        {
            p->tValue.~Callbacks_140765AB0();
            sub_0000000140B3AC60()->Free(p);
            *ppLink = pNext;
            --pTable->nSize;
            return;
        }
        ppLink = &p->pNext;
        p = pNext;
    }
}

// Drops the friends callbacks registered under the current handle, or says that there were none.
// 0x0000000140B87B00
void sub_0000000140B87B00()
{
    const int nHandle = g_0000000141CFC610;
    if (nHandle > 0)
    {
        Iterator_140B87B00 tWhere = Find((Table_140B87B00*)g_0000000141C1C018, nHandle);
        if (tWhere.pNode)
            Erase((Table_140B87B00*)g_0000000141C1C018, tWhere);
        else
            sub_0000000140B57020("PlatformServices", 4, "<>", 0, "FriendsCallbacks at handle %d weren't found and could not be unregistered.", nHandle);
    }
    sub_0000000140B8C700(sub_0000000140B8B7B0());
}
