typedef unsigned long long uint64_t;
uint64_t sub_0000000140064860(const void* key, uint64_t len);   // 0x0000000140064860

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct String_140CA9E50
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08
};

struct Node_140CA9E50
{
    Node_140CA9E50* pNext;                  // 0x00
    String_140CA9E50 tKey;                  // 0x08
};
Node_140CA9E50** sub_0000000140069FB0(unsigned long long nIndex, Node_140CA9E50** ppBucket, const String_140CA9E50* pKey);   // 0x0000000140069FB0

struct String_140035890
{
    char* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    unsigned long long nCapacity;   // 0x10  top bit: pData is the local buffer
    char aBuffer[16];               // 0x18
};
void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0

// A setting cached by name: the hash node and the value it maps to.
struct Entry_140C03BA0
{
    Entry_140C03BA0* pNext;                 // 0x00
    char aKey[0x30 - 0x08];                 // 0x08
    void* pValue;                           // 0x30
};

// The cache: a power-of-two bucket count and the buckets.
struct Table_140C03B10
{
    unsigned long long nBuckets;            // 0x00
    Entry_140C03BA0** ppBuckets;            // 0x08
};
Table_140C03B10* sub_0000000140C03B10();   // 0x0000000140C03B10

// What goes into the cache: the name and its value.
struct Pair_140C03BA0
{
    const char* szName;
    void* pValue;
};
void sub_0000000140C03DB0(Table_140C03B10* pTable, Entry_140C03BA0** ppOut, Pair_140C03BA0* pPair);   // 0x0000000140C03DB0

struct Settings_140C03BA0
{
    virtual void Slot00();
    virtual void Slot08();
    virtual void Slot10();
    virtual void Slot18();
    virtual void Slot20();
    virtual void Slot28();
    virtual void* Find(const char* szName);   // 0x30
};

struct Manager
{
    char pad000000[0x5087B8];
    Settings_140C03BA0 tSettings;           // 0x5087B8
};
Manager* sub_0000000140C062C0();   // 0x0000000140C062C0

extern const char g_000000014171F610[19];   // 0x000000014171F610 "ShareGameDataOptIn"

// The length of a string literal, or zero when it is empty.
template <unsigned long long N>
static inline unsigned long long Length_140C03BA0(const char (&aText)[N])
{
    return aText[0] ? N - 1 : 0;
}

// Looks the "ShareGameDataOptIn" setting up in the cache, asking the settings and caching the answer on a miss.
// 0x0000000140C03BA0
void* sub_0000000140C03BA0()
{
    Table_140C03B10* pTable = sub_0000000140C03B10();
    Entry_140C03BA0* pEntry;
    {
        String_140035890 tKey;
        sub_000000014005CDA0(&tKey, g_000000014171F610, Length_140C03BA0(g_000000014171F610));
        pEntry = nullptr;
        if (Entry_140C03BA0** ppBuckets = pTable->ppBuckets)
        {
            unsigned long long nHash = sub_0000000140064860(tKey.pData, tKey.nSize);
            unsigned long long nIndex = (pTable->nBuckets - 1) & nHash;
            pEntry = *(Entry_140C03BA0**)sub_0000000140069FB0(nIndex, (Node_140CA9E50**)&ppBuckets[nIndex], (const String_140CA9E50*)&tKey);
        }
        if (!(tKey.nCapacity & 0x8000000000000000ull))
        {
            void* p = tKey.pData;
            sub_0000000140BB4BD0()->Free(p);
        }
    }
    if (pEntry)
        return pEntry->pValue;
    void* pValue = sub_0000000140C062C0()->tSettings.Find(g_000000014171F610);
    if (!pValue)
        return nullptr;
    Pair_140C03BA0 tPair;
    tPair.szName = g_000000014171F610;
    tPair.pValue = pValue;
    Entry_140C03BA0* pNew;
    sub_0000000140C03DB0(pTable, &pNew, &tPair);
    return pNew->pValue;
}
