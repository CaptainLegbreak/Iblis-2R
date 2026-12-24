struct Table_1410C15B0
{
    unsigned long long nBuckets;            // 0x00
    void* ppBuckets;                        // 0x08
    unsigned long long nSize;               // 0x10
    float fMaxLoadFactor;                   // 0x18
};
struct Child_1410C15B0
{
    Table_1410C15B0 tFirst;                 // 0x00
    Table_1410C15B0 tSecond;                // 0x20
    Table_1410C15B0 tThird;                 // 0x40
};
struct Message_00000001411529D0;

struct Object_1410C15B0;
Object_1410C15B0* sub_00000001410C15B0(Object_1410C15B0* self);   // 0x00000001410C15B0
void sub_00000001410C1550(void* pContext, Child_1410C15B0* pObject);   // 0x00000001410C1550
bool sub_00000001410C1040(Table_1410C15B0* pTable, const Message_00000001411529D0* pMessage);   // 0x00000001410C1040

// An owning pointer to the three tables kept per id.
struct Object_1410C15B0
{
    Child_1410C15B0* pChild;

    __forceinline ~Object_1410C15B0()
    {
        if (pChild)
            sub_00000001410C1550(this, pChild);
    }
    __forceinline Child_1410C15B0* Release()
    {
        Child_1410C15B0* p = pChild;
        pChild = nullptr;
        return p;
    }
    __forceinline void Reset(Child_1410C15B0* p)
    {
        Child_1410C15B0* pOld = pChild;
        pChild = p;
        if (pOld)
            sub_00000001410C1550(this, pOld);
    }
};

struct Node_140138B30
{
    Node_140138B30* pNext;                  // 0x00
    unsigned long long nKey;                // 0x08
    Object_1410C15B0 tValue;                // 0x10
};

struct Set_140138B30
{
    unsigned long long nBuckets;            // 0x00
    Node_140138B30** pBuckets;              // 0x08

    static unsigned long long Hash(unsigned long long k)
    {
        k ^= k >> 33;
        k *= 0xFF51AFD7ED558CCDull;
        k ^= k >> 33;
        k *= 0xC4CEB9FE1A85EC53ull;
        k ^= k >> 33;
        return k;
    }

    Node_140138B30* Find(unsigned long long nKey) const
    {
        if (!pBuckets)
            return 0;
        Node_140138B30** ppSlot = &pBuckets[Hash(nKey) & (nBuckets - 1)];
        for (Node_140138B30* pNode = *ppSlot; pNode && nKey != pNode->nKey; pNode = pNode->pNext)
            ppSlot = &pNode->pNext;
        return *ppSlot;
    }
};

// Whether the hash set holds the 64-bit key. Defined here because link-time code generation knew that it leaves r11
// alone.
// 0x0000000140138B30
static __declspec(noinline) bool sub_0000000140138B30(const Set_140138B30* pSet, unsigned long long nKey)
{
    return pSet->Find(nKey) != 0;
}

Object_1410C15B0* sub_0000000140383220(Set_140138B30* pMap, const unsigned long long* pKey);   // 0x0000000140383220

struct Session_141098B50
{
    char a000[0x2C0];
    unsigned int nId;                       // 0x2C0
};
struct Response_141098B50
{
    char a00[0x18];
    Message_00000001411529D0** ppRecords;   // 0x18
    int nRecords;                           // 0x20
};
struct Request_141098B50
{
    void* p00;
    Session_141098B50* pSession;            // 0x08
    Response_141098B50* pResponse;          // 0x10
};

// Files the response's records under the session's id, making the id's tables the first time.
// 0x0000000141098B50
void sub_0000000141098B50(Request_141098B50* pThis, Set_140138B30* pMap)
{
    Response_141098B50* pResponse = pThis->pResponse;
    unsigned long long nKey = pThis->pSession->nId;
    if (!sub_0000000140138B30(pMap, nKey))
    {
        char aNew[sizeof(void*)];
        Object_1410C15B0* pNew = sub_00000001410C15B0((Object_1410C15B0*)aNew);
        Object_1410C15B0* pSlot = sub_0000000140383220(pMap, &nKey);
        pSlot->Reset(pNew->Release());
        ((Object_1410C15B0*)aNew)->~Object_1410C15B0();
    }
    Child_1410C15B0* pTables = pMap->Find(nKey)->tValue.pChild;
    for (int i = 0; i < pResponse->nRecords; ++i)
        sub_00000001410C1040(&pTables->tFirst, pResponse->ppRecords[i]);
}
