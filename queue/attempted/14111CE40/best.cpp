struct Node_140167010
{
    Node_140167010* pNext;                  // 0x00
    unsigned long long nKey;                // 0x08
    void* pValue;                           // 0x10
};

struct Set_140167010
{
    unsigned long long nBuckets;            // 0x00
    Node_140167010** pBuckets;              // 0x08

    static __forceinline unsigned long long Hash(unsigned long long k)
    {
        k ^= k >> 33;
        k *= 0xFF51AFD7ED558CCDull;
        k ^= k >> 33;
        k *= 0xC4CEB9FE1A85EC53ull;
        k ^= k >> 33;
        return k;
    }
    __forceinline Node_140167010* Find(unsigned long long nKey) const
    {
        if (!pBuckets)
            return 0;
        struct W_ppSlot_0 { Node_140167010** v; }; W_ppSlot_0 w_ppSlot; w_ppSlot.v = &pBuckets[Hash(nKey) & (nBuckets - 1)];
        for (Node_140167010* pNode = *w_ppSlot.v; pNode && nKey != pNode->nKey; pNode = pNode->pNext)
            w_ppSlot.v = &pNode->pNext;
        return *w_ppSlot.v;
    }
};
// 0x0000000140167010
static __declspec(noinline) bool sub_0000000140167010(const Set_140167010* pSet, unsigned long long nKey)
{
    return pSet->Find(nKey) != 0;
}

struct Map_1403CEE60
{
    void** sub_00000001403CEE60(const unsigned long long& nKeyRef);   // 0x00000001403CEE60
};

struct Object_141145B90;
void sub_0000000141145B90(void* pContext, Object_141145B90* pObject);   // 0x0000000141145B90

struct Object_141145BF0
{
    Object_141145B90* child;                // 0x00

    void Reset(Object_141145B90* pNew)
    {
        Object_141145B90* pOld = child;
        child = pNew;
        if (pOld)
            sub_0000000141145B90(this, pOld);
    }
    Object_141145B90* Release()
    {
        Object_141145B90* p = child;
        child = nullptr;
        return p;
    }
    Object_141145BF0& operator=(Object_141145BF0&& t)
    {
        Reset(t.Release());
        return *this;
    }
    ~Object_141145BF0()
    {
        if (child)
            sub_0000000141145B90(this, child);
    }
};
Object_141145BF0 sub_0000000141145BF0();   // 0x0000000141145BF0
#define Make sub_0000000141145BF0

void sub_00000001411191B0(void* pTable, void* pMessage);   // 0x00000001411191B0

struct Kind_14111CE40
{
    char aUnk000[0x2C0];
    unsigned int nId;                       // 0x2C0
};

struct Messages_14111CE40
{
    char aUnk00[0x18];
    void** ppMessages;                      // 0x18
    int nMessages;                          // 0x20
};

struct Response_14111CE40
{
    void* p00;                              // 0x00
    Kind_14111CE40* pKind;                  // 0x08
    Messages_14111CE40* pMessages;          // 0x10
};

struct Raw_14111CE40 { Object_141145BF0* Get() { return (Object_141145BF0*)this; } void* p; };

// Adds the messages of a response to the cache for its kind, making the cache on first use.
// 0x000000014111CE40
void sub_000000014111CE40(Response_14111CE40* pResponse, Set_140167010* pCaches)
{ 
    Messages_14111CE40* pMessages = pResponse->pMessages;
    const unsigned long long nKey = pResponse->pKind->nId;
    if (!sub_0000000140167010(pCaches, nKey))
    {
        *(Object_141145BF0*)((Map_1403CEE60*)pCaches)->sub_00000001403CEE60(nKey) = Make();
    }
    char* pCache = (char*)pCaches->Find(nKey)->pValue;
    for (int i = 0; i < pMessages->nMessages; ++i)
        sub_00000001411191B0(pCache + 0x20, pMessages->ppMessages[i]);

}
