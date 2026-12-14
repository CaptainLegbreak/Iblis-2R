// A node of an entry's key list.
struct KeyNode_14010DA40
{
    void* pKey;                         // 0x00
    KeyNode_14010DA40* pNext;           // 0x08
};

#pragma pack(push, 4)
struct Entry_140610610
{
    char pad00[0x04];
    int nId;                            // 0x04
    char pad08[0x24];
    KeyNode_14010DA40* pKeys;           // 0x2C
    char pad34[0x08];
    int nState;                         // 0x3C
};
#pragma pack(pop)

extern Entry_140610610** g_0000000141E122A0;   // 0x0000000141E122A0
extern unsigned long long g_0000000141E122A8;  // 0x0000000141E122A8
bool sub_00000001401ABE90(int nId);   // 0x00000001401ABE90

// Whether the entry's key list holds the key.
inline bool HasKey(Entry_140610610* pEntry, void* pKey)
{
    for (KeyNode_14010DA40* pNode = pEntry->pKeys; pNode; pNode = pNode->pNext)
    {
        if (pNode->pKey == pKey)
            return true;
    }
    return false;
}

// Finds the first active entry, other than the one given, that holds the key (any entry when the key is null) and passes the id check.
// 0x000000014010DA40
Entry_140610610* sub_000000014010DA40(void* pKey, Entry_140610610* pExclude)
{
    Entry_140610610** pEntry = g_0000000141E122A0;
    for (; pEntry != g_0000000141E122A0 + g_0000000141E122A8; ++pEntry)
    {
        Entry_140610610* pCurrent = *pEntry;
        if (pCurrent == pExclude || pCurrent->nState != 1)
            continue;
        if (pKey && !HasKey(pCurrent, pKey))
            continue;
        if (sub_00000001401ABE90(pCurrent->nId))
            break;
    }
    if (pEntry == g_0000000141E122A0 + g_0000000141E122A8)
        return 0;
    return *pEntry;
}
