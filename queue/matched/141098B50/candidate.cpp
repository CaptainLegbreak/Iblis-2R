extern "C" void* memset(void*, int, unsigned long long);
extern "C" void* memcpy(void*, const void*, unsigned long long);
#pragma intrinsic(memset, memcpy)
struct Caches_141098B50;
struct Node_140138B30
{
    Node_140138B30* pNext;                  // 0x00
    unsigned long long nKey;                // 0x08
    void* pValue;                           // 0x10
};

struct Set_140138B30
{
    unsigned long long nBuckets;            // 0x00
    Node_140138B30** pBuckets;              // 0x08

    static __forceinline unsigned long long Hash(unsigned long long k)
    {
        k ^= k >> 33;
        k *= 0xFF51AFD7ED558CCDull;
        k ^= k >> 33;
        k *= 0xC4CEB9FE1A85EC53ull;
        k ^= k >> 33;
        return k;
    }
    __forceinline Node_140138B30* Find(unsigned long long nKey) const
    {
        if (!pBuckets)
            return 0;
        Node_140138B30** ppSlot = &pBuckets[Hash(nKey) & (nBuckets - 1)];
        for (Node_140138B30* pNode = *ppSlot; pNode && nKey != pNode->nKey; pNode = pNode->pNext)
            ppSlot = &pNode->pNext;
        return *ppSlot;
    }
};
// 0x0000000140138B30
static __declspec(noinline) bool sub_0000000140138B30(const Set_140138B30* pSet, unsigned long long nKey)
{
    return pSet->Find(nKey) != 0;
}

struct Map_140383220
{
    void** sub_0000000140383220(const unsigned long long& nKeyRef);   // 0x0000000140383220
};

struct Object_1410C1550;
void sub_00000001410C1550(void* pContext, Object_1410C1550* pObject);   // 0x00000001410C1550

struct Object_1410C15B0
{
    Object_1410C1550* child;                // 0x00

    void Reset(Object_1410C1550* pNew)
    {
        struct W_pOld_1 { Object_1410C1550* v; }; W_pOld_1 w_pOld; w_pOld.v = child; Object_1410C1550*& pOld = w_pOld.v;   // non-original: decides a register
        child = pNew;
        if (pOld)
            sub_00000001410C1550(this, pOld);
    }
    Object_1410C1550* Release()
    {
        Object_1410C1550* p = child;
        child = nullptr;
        return p;
    }
    Object_1410C15B0& operator=(Object_1410C15B0&& t)
    {
        Reset(t.Release());
        return *this;
    }
    ~Object_1410C15B0()
    {
        if (child)
            sub_00000001410C1550(this, child);
    }
};
Object_1410C15B0 sub_00000001410C15B0();   // 0x00000001410C15B0
// iblis: differs its own unit writes the returned object as the first parameter

struct Message_0000000141150170;
struct Map_00000001410C1040
{
    bool Add(const Message_0000000141150170& tMessage);   // 0x00000001410C1040
};

struct Kind_141098B50
{
    char aUnk000[0x2C0];
    unsigned int nId;                       // 0x2C0
};

struct Messages_141098B50
{
    char aUnk00[0x18];
    void** ppMessages;                      // 0x18
    int nMessages;                          // 0x20

    __forceinline const Message_0000000141150170& Get(int n) const { return *(const Message_0000000141150170*)ppMessages[n]; }
};

struct Response_141098B50
{
    void* p00;                              // 0x00
    Kind_141098B50* pKind;                  // 0x08
    Messages_141098B50* pMessages;          // 0x10
};

struct Caches_141098B50
{
    Map_00000001410C1040 tFirst;            // 0x00
};

// Adds the messages of a response to the cache for its kind, making the cache on first use.
// 0x0000000141098B50
void sub_0000000141098B50(Response_141098B50* pResponse, Set_140138B30* pCaches)
{
    Messages_141098B50* pMessages = pResponse->pMessages;
    char aBuffer[16];
    aBuffer[0] = 0;   // non-original: a buffer the optimizer drops; the locals then stay out of the parameters' home slots
    const unsigned long long nKey = pResponse->pKind->nId;
    if (!sub_0000000140138B30(pCaches, nKey))
    {
        *(Object_1410C15B0*)((Map_140383220*)pCaches)->sub_0000000140383220(nKey) = sub_00000001410C15B0();
    }
    Map_00000001410C1040& tMap = ((Caches_141098B50*)pCaches->Find(nKey)->pValue)->tFirst;
    for (int nOnce = 1; nOnce; --nOnce) {}   // non-original: an empty loop, no code; settles the order of the instructions
    for (int i = 0; i < pMessages->nMessages; ++i)
        tMap.Add(*(const Message_0000000141150170*)pMessages->ppMessages[i]);
}
