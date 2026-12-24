#include <initializer_list>
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
struct AllocatorSlots
{
    void* pfSlot0;
    void* (*pfAllocate)(IAllocator_415AEB00* pAllocator, unsigned long long nSize, unsigned long long nAlign);
};
// Reads the slot first, then calls it.
inline void* Allocate16(unsigned long long nSize)
{
    IAllocator_415AEB00* pAllocator = sub_0000000140B3AC60();
    void* (*pfAllocate)(IAllocator_415AEB00*, unsigned long long, unsigned long long) = (*reinterpret_cast<AllocatorSlots**>(pAllocator))->pfAllocate;
    return pfAllocate(pAllocator, nSize, 16);
}
// A text and its length.
struct TextView_14003B580
{
    const char* pText;                      // 0x00
    unsigned long long nLength;             // 0x08
    constexpr TextView_14003B580(const char* pNewText) : pText(pNewText), nLength(__builtin_strlen(pNewText)) {}
};
struct Entry_140698AC0
{
    unsigned int nKey;                      // 0x00
    TextView_14003B580 tValue;              // 0x08
};
struct D2BucketTable;
void Member_14006EFD0(D2BucketTable* pTable);   // 0x0000000140077120
struct Map_1406990D0;
Map_1406990D0* sub_00000001406990D0(Map_1406990D0* pThis, const Map_1406990D0* pOther);   // 0x00000001406990D0
struct Map_14003B580;
void Map_140698AC0(Map_14003B580* pThis, std::initializer_list<Entry_140698AC0> tEntries, const void* pUnused2, const void* pUnused3, const void* pUnused4);   // 0x0000000140698AC0
// iblis: differs the constructor, called as a function; it takes three more arguments that it never reads (every call keeps the fifth's slot in its frame)
// A map from a number to a text.
struct Map_14003B580
{
    unsigned long long nBucketCount;        // 0x00
    void* ppBuckets;                        // 0x08
    unsigned long long nSize;               // 0x10
    float fMaxLoadFactor;                   // 0x18
    Map_14003B580()
    {
        nBucketCount = 8;
        nSize = 0;
        ppBuckets = nullptr;
        fMaxLoadFactor = 1.0f;
    }
    Map_14003B580(std::initializer_list<Entry_140698AC0> tEntries) { Map_140698AC0(this, tEntries, nullptr, nullptr, nullptr); }
    Map_14003B580(const Map_14003B580& tOther)
    {
        sub_00000001406990D0(reinterpret_cast<Map_1406990D0*>(this), reinterpret_cast<const Map_1406990D0*>(&tOther));
    }
    ~Map_14003B580() { Member_14006EFD0(reinterpret_cast<D2BucketTable*>(this)); }
};
// A number and its map.
struct MapPair_14003B580
{
    int nKey;                               // 0x00
    Map_14003B580 tMap;                     // 0x08
    MapPair_14003B580(int nNewKey, const Map_14003B580& tNewMap) : nKey(nNewKey), tMap(tNewMap) {}
    MapPair_14003B580(const MapPair_14003B580& tOther) : nKey(tOther.nKey), tMap(tOther.tMap) {}
    ~MapPair_14003B580();   // 0x0000000140696D90
};
struct Node_14003B580
{
    Node_14003B580* pNext;                  // 0x00
    MapPair_14003B580 tPair;                // 0x08
};
struct BlzIntHashTable
{
    unsigned long long nBucketCount;        // 0x00
    Node_14003B580** ppBuckets;             // 0x08
    unsigned long long nSize;               // 0x10
    float fMaxLoadFactor;                   // 0x18
};
extern BlzIntHashTable g_0000000141D3A1B0;   // 0x0000000141D3A1B0
// iblis: differs the map as a struct; the other units take only its address
void sub_0000000140699370(BlzIntHashTable* pUnused, unsigned long long nRequested);   // 0x0000000140699370
void sub_000000014152B000();   // 0x000000014152B000
extern "C" int atexit(void (__cdecl* pFunc)(void));   // 0x00000001414DFAEC

inline unsigned long long HashKey(long long nKey)
{
    unsigned long long h = nKey;
    h = (h ^ (h >> 33)) * 0xFF51AFD7ED558CCDull;
    h = (h ^ (h >> 33)) * 0xC4CEB9FE1A85EC53ull;
    return h ^ (h >> 33);
}
inline Node_14003B580** FindLink(Node_14003B580** ppLink, const int& nKey)
{
    for (Node_14003B580* pNode = *ppLink; pNode; pNode = pNode->pNext)
    {
        if (nKey == pNode->tPair.nKey)
            break;
        ppLink = &pNode->pNext;
    }
    return ppLink;
}
// Adds a pair unless its key is there. The table grows when it gets too full.
inline void Insert(const MapPair_14003B580& tPair)
{
    const unsigned long long nHash = HashKey(tPair.nKey);
    if (!g_0000000141D3A1B0.ppBuckets)
        sub_0000000140699370(nullptr, g_0000000141D3A1B0.nBucketCount);
    Node_14003B580** ppLink = FindLink(&g_0000000141D3A1B0.ppBuckets[nHash & (g_0000000141D3A1B0.nBucketCount - 1)], tPair.nKey);
    if (*ppLink)
        return;
    Node_14003B580* pNode = (Node_14003B580*)Allocate16(sizeof(Node_14003B580));
    pNode->pNext = nullptr;
    pNode->tPair.nKey = tPair.nKey;
    sub_00000001406990D0(reinterpret_cast<Map_1406990D0*>(&pNode->tPair.tMap), reinterpret_cast<const Map_1406990D0*>(&tPair.tMap));
    *ppLink = pNode;
    ++g_0000000141D3A1B0.nSize;
    if ((float)g_0000000141D3A1B0.nSize / (float)g_0000000141D3A1B0.nBucketCount > g_0000000141D3A1B0.fMaxLoadFactor)
        sub_0000000140699370(nullptr, g_0000000141D3A1B0.nBucketCount * 2);
}

inline void InsertAll(std::initializer_list<MapPair_14003B580> tPairs)
{
    g_0000000141D3A1B0.nBucketCount = 8;
    g_0000000141D3A1B0.nSize = 0;
    g_0000000141D3A1B0.ppBuckets = nullptr;
    g_0000000141D3A1B0.fMaxLoadFactor = 1.0f;
    for (const MapPair_14003B580& tPair : tPairs)
        Insert(tPair);
}

// Fills a global map of maps from lists of numbers and names at start-up (the compiler's dynamic initializer of the map).
// 0x000000014003B580
void sub_000000014003B580()
{
    InsertAll({
        { 0, Map_14003B580({
            { 0, "death" }, { 1, "neutral" }, { 2, "walk" }, { 3, "run" },
            { 4, "gethit" }, { 5, "townneutral" }, { 6, "townwalk" }, { 7, "attack1" },
            { 8, "attack2" }, { 9, "block" }, { 10, "cast" }, { 11, "throw" },
            { 12, "kick" }, { 13, "skill1" }, { 14, "skill2" }, { 15, "skill3" },
            { 16, "skill4" }, { 17, "dead" }, { 18, "sequence" }, { 19, "knockback" } }) },
        { 1, Map_14003B580({
            { 0, "reset" }, { 0, "death" }, { 1, "neutral" }, { 2, "walk" },
            { 3, "gethit" }, { 4, "attack1" }, { 5, "attack2" }, { 6, "block" },
            { 7, "cast" }, { 8, "skill1" }, { 9, "skill2" }, { 10, "skill3" },
            { 11, "skill4" }, { 12, "dead" }, { 13, "knockback" }, { 14, "sequence" },
            { 15, "run" } }) },
        { 2, Map_14003B580({
            { 0, "neutral" }, { 1, "operating" }, { 2, "opened" }, { 3, "special0" },
            { 4, "special1" }, { 5, "special2" }, { 6, "special3" }, { 7, "special4" } }) },
        { 4, Map_14003B580({
            { 0, "neutral" }, { 5, "flip" } }) },
        { 5, Map_14003B580() },
        { 3, Map_14003B580() },
    });
    atexit(sub_000000014152B000);
}
