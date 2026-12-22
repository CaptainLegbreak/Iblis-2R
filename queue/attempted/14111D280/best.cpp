struct Table_141145BF0
{
    unsigned long long nBuckets;            // 0x00
    void* ppBuckets;                        // 0x08
    unsigned long long nSize;               // 0x10
    float fMaxLoadFactor;                   // 0x18
};
struct Child_141145BF0
{
    Table_141145BF0 tFirst;                 // 0x00
    Table_141145BF0 tSecond;                // 0x20
    Table_141145BF0 tThird;                 // 0x40
};
struct Message_00000001411D7210;

struct Object_141145BF0;
Object_141145BF0* sub_0000000141145BF0(Object_141145BF0* self);   // 0x0000000141145BF0
void sub_0000000141145B90(void* pContext, Child_141145BF0* pObject);   // 0x0000000141145B90
bool sub_0000000141145680(Table_141145BF0* pTable, const Message_00000001411D7210* pMessage);   // 0x0000000141145680

// An owning pointer to the three tables kept per id.
struct Object_141145BF0
{
    Child_141145BF0* pChild;

    __forceinline ~Object_141145BF0()
    {
        if (pChild)
            sub_0000000141145B90(this, pChild);
    }
    __forceinline Child_141145BF0* Release()
    {
        Child_141145BF0* p = pChild;
        pChild = nullptr;
        return p;
    }
    __forceinline void Reset(Child_141145BF0* p)
    {
        Child_141145BF0* pOld = pChild;
        pChild = p;
        if (pOld)
            sub_0000000141145B90(this, pOld);
    }
};

struct Node_140167010
{
    Node_140167010* pNext;                  // 0x00
    unsigned long long nKey;                // 0x08
    Object_141145BF0 tValue;                // 0x10
};

struct Set_140167010
{
    unsigned long long nBuckets;            // 0x00
    Node_140167010** pBuckets;              // 0x08

    static unsigned long long Hash(unsigned long long k)
    {
        k ^= k >> 33;
        k *= 0xFF51AFD7ED558CCDull;
        k ^= k >> 33;
        k *= 0xC4CEB9FE1A85EC53ull;
        k ^= k >> 33;
        return k;
    }

    Node_140167010* Find(unsigned long long nKey) const
    {
        if (!pBuckets)
            return 0;
        Node_140167010** ppSlot = &pBuckets[Hash(nKey) & (nBuckets - 1)];
        for (Node_140167010* pNode = *ppSlot; pNode && nKey != pNode->nKey; pNode = pNode->pNext)
            ppSlot = &pNode->pNext;
        return *ppSlot;
    }
};

// Whether the hash set holds the 64-bit key. Defined here because link-time code generation knew that it leaves r11
// alone.
// 0x0000000140167010
static __declspec(noinline) bool sub_0000000140167010(const Set_140167010* pSet, unsigned long long nKey)
{
    return pSet->Find(nKey) != 0;
}

Object_141145BF0* sub_00000001403CEE60(Set_140167010* pMap, const unsigned long long* pKey);   // 0x00000001403CEE60

struct Session_14111D280
{
    char a000[0x2C0];
    unsigned int nId;                       // 0x2C0
};
struct Response_14111D280
{
    char a00[0x18];
    Message_00000001411D7210** ppRecords;   // 0x18
    int nRecords;                           // 0x20
};
struct Request_14111D280
{
    void* p00;
    Session_14111D280* pSession;            // 0x08
    Response_14111D280* pResponse;          // 0x10
};

// Files the response's records under the session's id, making the id's tables the first time.
// 0x000000014111D280
void sub_000000014111D280(Request_14111D280* pThis, Set_140167010* pMap)
{
    Response_14111D280* pResponse = pThis->pResponse;
    unsigned long long nKey = pThis->pSession->nId;
    if (!sub_0000000140167010(pMap, nKey))
    {
        char aNew[sizeof(void*)];
        Object_141145BF0* pNew = sub_0000000141145BF0((Object_141145BF0*)aNew);
        Object_141145BF0* pSlot = sub_00000001403CEE60(pMap, &nKey);
        pSlot->Reset(pNew->Release());
        ((Object_141145BF0*)aNew)->~Object_141145BF0();
    }
    Child_141145BF0* pTables = pMap->Find(nKey)->tValue.pChild;
    for (int i = 0; i < pResponse->nRecords; ++i)
        sub_0000000141145680(&pTables->tFirst, pResponse->ppRecords[i]);
}
