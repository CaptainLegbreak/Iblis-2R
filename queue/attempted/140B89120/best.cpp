typedef unsigned long long uint64_t;
uint64_t sub_000000014005F960(const void* key, uint64_t len);   // 0x000000014005F960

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

// The cache: a power-of-two bucket count and the buckets.
struct Table_140B89090
{
    unsigned long long nBuckets;            // 0x00
    Entry_140B89120** ppBuckets;            // 0x08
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

struct Manager
{
    char pad000000[0x5087B8];
    Settings_140B89120 tSettings;           // 0x5087B8
};
Manager* sub_0000000140B8B7B0();   // 0x0000000140B8B7B0

extern const char g_0000000141633418[19];   // 0x0000000141633418 "ShareGameDataOptIn"

// The length of a string literal, or zero when it is empty.
template <unsigned long long N>
static inline unsigned long long Length_140B89120(const char (&aText)[N])
{
    return aText[0] ? N - 1 : 0;
}

// Looks the "ShareGameDataOptIn" setting up in the cache, asking the settings and caching the answer on a miss.
// 0x0000000140B89120
void* sub_0000000140B89120()
{
    Table_140B89090* pTable = sub_0000000140B89090();
    Entry_140B89120* pEntry;
    {
        String_1400357E0 tKey;
        sub_000000014005CDB0(&tKey, g_0000000141633418, Length_140B89120(g_0000000141633418));
        pEntry = nullptr;
        if (Entry_140B89120** ppBuckets = pTable->ppBuckets)
        {
            unsigned long long nHash = sub_000000014005F960(tKey.pData, tKey.nSize);
            unsigned long long nIndex = (pTable->nBuckets - 1) & nHash;
            pEntry = *(Entry_140B89120**)sub_0000000140064A60(nIndex, (Node_140C2E2D0**)&ppBuckets[nIndex], (const String_140C2E2D0*)&tKey);
        }
        if (!(tKey.nCapacity & 0x8000000000000000ull))
        {
            void* p = tKey.pData;
            sub_0000000140B3AC60()->Free(p);
        }
    }
    if (pEntry)
        return pEntry->pValue;
    void* pValue = sub_0000000140B8B7B0()->tSettings.Find(g_0000000141633418);
    if (!pValue)
        return nullptr;
    Pair_140B89120 tPair;
    tPair.szName = g_0000000141633418;
    tPair.pValue = pValue;
    Entry_140B89120* pNew;
    sub_0000000140B89330(pTable, &pNew, &tPair);
    return pNew->pValue;
}
