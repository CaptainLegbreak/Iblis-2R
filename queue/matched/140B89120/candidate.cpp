unsigned long long sub_000000014005F960(const void* pKey, unsigned long long nKeyLength);   // 0x000000014005F960
__forceinline unsigned long long HashText(const void* p, unsigned long long n) { return sub_000000014005F960(p, n); }

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct String_140C2E2D0
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08
};

struct Node_140C2E2D0
{
    Node_140C2E2D0* pNext;                  // 0x00
    String_140C2E2D0 tKey;                  // 0x08
};
Node_140C2E2D0** sub_0000000140064A60(unsigned long long nIndex, Node_140C2E2D0** ppBucket, const String_140C2E2D0* pKey);   // 0x0000000140064A60

struct String_1400357E0
{
    char* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    unsigned long long nCapacity;   // 0x10  top bit: pData is the local buffer
    char aBuffer[16];               // 0x18
};
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0

// A setting cached by name: the hash node and the value it maps to.
struct Entry_140B89120
{
    Entry_140B89120* pNext;                 // 0x00
    char aKey[0x30 - 0x08];                 // 0x08
    void* pValue;                           // 0x30
};

struct Pair_140B89120;
// What an insert gives back: the node with its place, and whether it is new.
struct Result_140B89120
{
    Entry_140B89120* pNode;
    Entry_140B89120** ppBucket;
    Entry_140B89120** ppEnd;
    bool bNew;
};
// The cache: a power-of-two bucket count and the buckets.
struct Table_140B89090
{
    unsigned long long nBuckets;            // 0x00
    Entry_140B89120** ppBuckets;            // 0x08

    struct Iterator
    {
        Entry_140B89120* pNode;
        Entry_140B89120** ppBucket;
        Entry_140B89120** ppEnd;
        __forceinline Iterator(Entry_140B89120* p, Entry_140B89120** pp, Entry_140B89120** ppLast) : pNode(p), ppBucket(pp), ppEnd(ppLast) {}
    };
    __forceinline Iterator End() const { return Iterator(nullptr, ppBuckets + nBuckets, ppBuckets + nBuckets); }
    __forceinline Iterator Find(const String_1400357E0& tKey, const char* pText) const
    {
        Entry_140B89120** const ppList = ppBuckets;
        if (!ppList)
            return End();
        unsigned long long nHash = HashText(pText, tKey.nSize);
        nHash &= nBuckets - 1;
        const unsigned long long& nIndex = nHash;
        Entry_140B89120** const ppFound = &ppList[nIndex];
        Entry_140B89120* const pNode = *(Entry_140B89120**)sub_0000000140064A60(nIndex, (Node_140C2E2D0**)ppFound, (const String_140C2E2D0*)&tKey);
        Entry_140B89120** ppBucket = ppFound;
        if (!pNode)
            ppBucket = ppBuckets + nBuckets;
        return Iterator(pNode, ppBucket, ppList + nBuckets);
    }
    __forceinline Entry_140B89120* Insert(Pair_140B89120& tPair);
    __forceinline Iterator FindText(const char* szName, unsigned long long nLength) const
    {
        String_1400357E0 tKey;
        sub_000000014005CDB0(&tKey, szName, nLength);
        char* const pText = tKey.pData;
        const Iterator tFound = Find(tKey, pText);
        if (!(tKey.nCapacity & 0x8000000000000000ull))
            sub_0000000140B3AC60()->Free(pText);
        return tFound;
    }
};
Table_140B89090* sub_0000000140B89090();   // 0x0000000140B89090

// What goes into the cache: the name and its value.
struct Pair_140B89120
{
    const char* szName;
    void* pValue;
};
void sub_0000000140B89330(Table_140B89090* pTable, Entry_140B89120** ppOut, Pair_140B89120* pPair);   // 0x0000000140B89330

struct Settings_140B89120
{
    virtual void Slot00();
    virtual void Slot08();
    virtual void Slot10();
    virtual void Slot18();
    virtual void Slot20();
    virtual void Slot28();
    virtual void* Find(const char* szName);   // 0x30
};

struct Registry_140B8B7B0
{
    char pad000000[0x508788];
    Settings_140B89120 tSettings;           // 0x508788
};
Registry_140B8B7B0* sub_0000000140B8B7B0();   // 0x0000000140B8B7B0

// "ShareGameDataOptIn"
extern const char g_0000000141633418[19];   // 0x0000000141633418

// The length of a string literal, or zero when it is empty.
template <unsigned long long N>
static inline unsigned long long Length_140B89120(const char (&aText)[N])
{
    return aText[0] ? N - 1 : 0;
}

__forceinline Entry_140B89120* Table_140B89090::Insert(Pair_140B89120& tPair)
{
    Result_140B89120 tNew;
    sub_0000000140B89330(this, (Entry_140B89120**)&tNew, &tPair);
    return tNew.pNode;
}

// Looks the "ShareGameDataOptIn" setting up in the cache, asking the settings and caching the answer on a miss.
// 0x0000000140B89120
void* sub_0000000140B89120()
{
    Table_140B89090* pTable = sub_0000000140B89090();
    const auto it = pTable->FindText(g_0000000141633418, Length_140B89120(g_0000000141633418));
    if (it.pNode)
        return it.pNode->pValue;
    void* pValue = sub_0000000140B8B7B0()->tSettings.Find(g_0000000141633418);
    if (!pValue)
        return nullptr;
    Pair_140B89120 tPair = { g_0000000141633418, pValue };
    return pTable->Insert(tPair)->pValue;
}
