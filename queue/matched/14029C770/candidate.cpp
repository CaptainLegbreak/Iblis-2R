struct HashNode_140477BD0
{
    HashNode_140477BD0* pNext;      // 0x00
    unsigned short wKey;            // 0x08
};

struct HashTable_140477BD0
{
    unsigned long long nBuckets;    // 0x00
    HashNode_140477BD0** ppBuckets; // 0x08

    static unsigned long long Hash(unsigned long long k)
    {
        k ^= k >> 33;
        k *= 0xFF51AFD7ED558CCDull;
        k ^= k >> 33;
        k *= 0xC4CEB9FE1A85EC53ull;
        k ^= k >> 33;
        return k;
    }

    HashNode_140477BD0* Find(unsigned short wKey) const
    {
        if (!ppBuckets)
            return nullptr;
        HashNode_140477BD0** ppSlot = &ppBuckets[Hash(wKey) & (nBuckets - 1)];
        for (HashNode_140477BD0* pNode = *ppSlot; pNode && wKey != pNode->wKey; pNode = pNode->pNext)
            ppSlot = &pNode->pNext;
        return *ppSlot;
    }
};

extern bool g_0000000141DEBF76;                  // 0x0000000141DEBF76
extern HashTable_140477BD0 g_000000014190A400;   // 0x000000014190A400
extern HashTable_140477BD0 g_000000014190A420;   // 0x000000014190A420

namespace
{
// The verified callee, kept in this unit so the compiler knows which registers it leaves alone, as LTCG did.
// 0x0000000140477BD0
__declspec(noinline) bool sub_0000000140477BD0(unsigned short wKey)
{
    const HashTable_140477BD0* pTable = g_0000000141DEBF76 ? &g_000000014190A420 : &g_000000014190A400;
    return pTable->Find(wKey) != nullptr;
}
}

// Validates a chronicle entry's spawner; warns and accepts when the spawner is invalid.
struct DataTables_14009AA00
{
    char unk0x0000[0x15A0];
    char* pChronicleRecords;      // 0x15C0
    unsigned int nChronicleRecords; // 0x15C8
};
extern DataTables_14009AA00* g_0000000141D259F0;   // 0x0000000141D259F0
void sub_000000014075F490(const char* szLogName, const char* szFormat, ...);   // 0x000000014075F490

struct Entry_14029C770
{
    unsigned int nId;             // 0x00
    unsigned char nType;          // 0x04
    char unk0x05;
    unsigned short nSpawner;      // 0x06
};

// 0x000000014029C770
bool sub_000000014029C770(Entry_14029C770* pEntry)
{
    const unsigned char nType = pEntry->nType;
    if (nType != 2)
    {
        if (pEntry->nId >= g_0000000141D259F0->nChronicleRecords)
            return false;
        if (!(g_0000000141D259F0->pChronicleRecords + (unsigned long long)pEntry->nId * 0x1C0))
            return false;
        if (pEntry->nSpawner && sub_0000000140477BD0(pEntry->nSpawner))
            return true;
        sub_000000014075F490("sValidateChronicalEntry", "WARN: Encountered chronical entry with invalid spawner, entryType=%u", nType);
        return true;
    }
    return pEntry->nSpawner == 0 && sub_0000000140477BD0((unsigned short)pEntry->nId);
}
