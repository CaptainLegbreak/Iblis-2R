extern "C" void* memset(void*, int, unsigned long long);
extern "C" void* memcpy(void*, const void*, unsigned long long);
#pragma intrinsic(memset, memcpy)
struct Caches_14111D060;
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
        Node_140167010** ppSlot = &pBuckets[Hash(nKey) & (nBuckets - 1)];
        for (Node_140167010* pNode = *ppSlot; pNode && nKey != pNode->nKey; pNode = pNode->pNext)
            ppSlot = &pNode->pNext;
        return *ppSlot;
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
        struct W_pOld_1 { Object_141145B90* v; }; W_pOld_1 w_pOld; w_pOld.v = child; Object_141145B90*& pOld = w_pOld.v;   // non-original: decides a register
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
// iblis: differs its own unit writes the returned object as the first parameter

struct Message_00000001411D5680;
struct Map_0000000141119410
{
    bool Add(const Message_00000001411D5680& tMessage);   // 0x0000000141119410
};

struct Kind_14111D060
{
    char aUnk000[0x2C0];
    unsigned int nId;                       // 0x2C0
};

struct Messages_14111D060
{
    char aUnk00[0x18];
    void** ppMessages;                      // 0x18
    int nMessages;                          // 0x20

    __forceinline const Message_00000001411D5680& Get(int n) const { return *(const Message_00000001411D5680*)ppMessages[n]; }
};

struct Response_14111D060
{
    void* p00;                              // 0x00
    Kind_14111D060* pKind;                  // 0x08
    Messages_14111D060* pMessages;          // 0x10
};

struct Caches_14111D060
{
    char tFirst[0x20];                      // 0x00
    char tSecond[0x20];                     // 0x20
    Map_0000000141119410 tThird;            // 0x40
};

// Adds the messages of a response to the cache for its kind, making the cache on first use.
// 0x000000014111D060
void sub_000000014111D060(Response_14111D060* pResponse, Set_140167010* pCaches)
{
    Messages_14111D060* pMessages = pResponse->pMessages;
    char aBuffer[16];
    aBuffer[0] = 0;   // non-original: a buffer the optimizer drops; the locals then stay out of the parameters' home slots
    const unsigned long long nKey = pResponse->pKind->nId;
    if (!sub_0000000140167010(pCaches, nKey))
    {
        *(Object_141145BF0*)((Map_1403CEE60*)pCaches)->sub_00000001403CEE60(nKey) = sub_0000000141145BF0();
    }
    Map_0000000141119410& tMap = ((Caches_14111D060*)pCaches->Find(nKey)->pValue)->tThird;
    for (int i = 0; i < pMessages->nMessages; ++i)
        tMap.Add(*(const Message_00000001411D5680*)pMessages->ppMessages[i]);
}
