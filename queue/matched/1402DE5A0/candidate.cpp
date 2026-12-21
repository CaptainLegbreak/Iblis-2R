struct HashNode_1404C3AB0
{
    HashNode_1404C3AB0* pNext;      // 0x00
    unsigned short wKey;            // 0x08
};

struct HashTable_1404C3AB0
{
    unsigned long long nBuckets;    // 0x00
    HashNode_1404C3AB0** ppBuckets; // 0x08

    static unsigned long long Hash(unsigned long long k)
    {
        k ^= k >> 33;
        k *= 0xFF51AFD7ED558CCDull;
        k ^= k >> 33;
        k *= 0xC4CEB9FE1A85EC53ull;
        k ^= k >> 33;
        return k;
    }

    HashNode_1404C3AB0* Find(unsigned short wKey) const
    {
        if (!ppBuckets)
            return nullptr;
        HashNode_1404C3AB0** ppSlot = &ppBuckets[Hash(wKey) & (nBuckets - 1)];
        for (HashNode_1404C3AB0* pNode = *ppSlot; pNode && wKey != pNode->wKey; pNode = pNode->pNext)
            ppSlot = &pNode->pNext;
        return *ppSlot;
    }
};

extern bool g_0000000141EDB11E;                  // 0x0000000141EDB11E
extern HashTable_1404C3AB0 g_00000001419F95F0;   // 0x00000001419F95F0
extern HashTable_1404C3AB0 g_00000001419F9610;   // 0x00000001419F9610

namespace
{
// The verified callee, kept in this unit so the compiler knows which registers it leaves alone, as LTCG did.
// 0x00000001404C3AB0
__declspec(noinline) bool sub_00000001404C3AB0(unsigned short wKey)
{
    const HashTable_1404C3AB0* pTable = g_0000000141EDB11E ? &g_00000001419F9610 : &g_00000001419F95F0;
    return pTable->Find(wKey) != nullptr;
}
}

// Validates a chronicle entry's spawner; warns and accepts when the spawner is invalid.
struct DataTables_1400AB780
{
    char unk0x0000[0x15C0];
    char* pChronicleRecords;      // 0x15C0
    unsigned int nChronicleRecords; // 0x15C8
};
extern DataTables_1400AB780* g_0000000141E14C70;   // 0x0000000141E14C70
void sub_00000001407D03D0(const char* szLogName, const char* szFormat, ...);   // 0x00000001407D03D0

struct Entry_1402DE5A0
{
    unsigned int nId;             // 0x00
    unsigned char nType;          // 0x04
    char unk0x05;
    unsigned short nSpawner;      // 0x06
};

// 0x00000001402DE5A0
bool sub_00000001402DE5A0(Entry_1402DE5A0* pEntry)
{
    const unsigned char nType = pEntry->nType;
    if (nType != 2)
    {
        if (pEntry->nId >= g_0000000141E14C70->nChronicleRecords)
            return false;
        if (!(g_0000000141E14C70->pChronicleRecords + (unsigned long long)pEntry->nId * 0x1C0))
            return false;
        if (pEntry->nSpawner && sub_00000001404C3AB0(pEntry->nSpawner))
            return true;
        sub_00000001407D03D0("sValidateChronicalEntry", "WARN: Encountered chronical entry with invalid spawner, entryType=%u", nType);
        return true;
    }
    return pEntry->nSpawner == 0 && sub_00000001404C3AB0((unsigned short)pEntry->nId);
}
