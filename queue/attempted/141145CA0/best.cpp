// Replaces, in the list kept under a key, the entry whose two ids match the new message's, with the new message.
// Returns false when the key is not in the map or no entry matches.
#pragma pack(push, 4)
struct Message_0000000141175800
{
    void** pVtbl;                               // 0x00
    void* p08;                                  // 0x08
    int n10;                                    // 0x10
    void* p14;                                  // 0x14  two fields cleared together
    int n1C;                                    // 0x1C

    unsigned int GetId() const { return *reinterpret_cast<const unsigned int*>(reinterpret_cast<const char*>(this) + 0x18); }
};
#pragma pack(pop)

inline unsigned long long Mix_141145E00(unsigned long long x)
{
    x ^= x >> 33;
    x *= 0xff51afd7ed558ccdULL;
    x ^= x >> 33;
    x *= 0xc4ceb9fe1a85ec53ULL;
    x ^= x >> 33;
    return x;
}
inline void Combine_141145E00(unsigned long long& nSeed, unsigned int n)
{
    nSeed ^= Mix_141145E00(n) + 0x9e3779b9u + (nSeed << 6) + (nSeed >> 2);
}
inline unsigned long long Hash_141145E00(const Message_0000000141175800& tKey)
{
    unsigned long long nSeed = 0;
    Combine_141145E00(nSeed, tKey.GetId());
    return nSeed;
}

struct Node_141145E00
{
    Node_141145E00* pNext;                      // 0x00
    Message_0000000141175800 tKey;              // 0x08
};

inline Node_141145E00** FindLink_141145E00(Node_141145E00** ppLink, const Message_0000000141175800& tKey)
{
    Node_141145E00* pNode = *ppLink;
    while (pNode)
    {
        if (tKey.GetId() == pNode->tKey.GetId())
            break;
        ppLink = &pNode->pNext;
        pNode = *ppLink;
    }
    return ppLink;
}

// The ids an entry is matched by.
struct Ids_141145CA0
{
    char pad00[0x18];
    unsigned long long nLow;                    // 0x18
    unsigned long long nHigh;                   // 0x20
};

struct Entry_141145CA0;
struct EntryVtbl_141145CA0
{
    void* aSlots[3];
    void (*pSlot18)(Entry_141145CA0*);          // 0x18
};
struct Entry_141145CA0
{
    EntryVtbl_141145CA0* pVtbl;                 // 0x00
    char pad08[0x50 - 0x08];
    Ids_141145CA0* pIds;                        // 0x50
};

struct DefaultHolder_141145CA0
{
    char pad00[0x50];
    Ids_141145CA0* pIds;                        // 0x50
};
extern DefaultHolder_141145CA0* g_0000000141E0FE40;   // 0x0000000141E0FE40
// iblis: differs local holder view of the default instance pointer

__forceinline const Ids_141145CA0& Ids_141145CA0Of(const Entry_141145CA0* pEntry)
{
    const Ids_141145CA0* pIds = pEntry->pIds;
    if (!pIds)
        pIds = g_0000000141E0FE40->pIds;
    return *pIds;
}

__forceinline Entry_141145CA0** FindSame_141145CA0(Entry_141145CA0** ppIt, Entry_141145CA0** ppLast, const Entry_141145CA0* pNew)
{
    for (; ppIt != ppLast; ++ppIt)
    {
        if (Ids_141145CA0Of(*ppIt).nHigh == Ids_141145CA0Of(pNew).nHigh
            && Ids_141145CA0Of(*ppIt).nLow == Ids_141145CA0Of(pNew).nLow)
            break;
    }
    return ppIt;
}

// The list kept under a key.
struct List_141145CA0
{
    Entry_141145CA0** ppEntries;                // 0x00
    int nCount;                                 // 0x08
};

struct Map_141145E00
{
    unsigned long long nBuckets;                // 0x00
    Node_141145E00** ppBuckets;                 // 0x08

    bool sub_0000000141145CA0(const Message_0000000141175800& tKey, Entry_141145CA0* pNew);
};
struct RepeatedPtrField_141122570;
RepeatedPtrField_141122570* sub_0000000141145E00(Map_141145E00* pMap, const Message_0000000141175800* pKey);   // 0x0000000141145E00
void sub_0000000141204150(Entry_141145CA0* pDest, Entry_141145CA0* pSource);   // 0x0000000141204150

// 0x0000000141145CA0
bool Map_141145E00::sub_0000000141145CA0(const Message_0000000141175800& tKey, Entry_141145CA0* pNew)
{
    if (!ppBuckets)
        return false;
    if (!*FindLink_141145E00(&ppBuckets[Hash_141145E00(tKey) & (nBuckets - 1)], tKey))
        return false;
    List_141145CA0* pList = reinterpret_cast<List_141145CA0*>(sub_0000000141145E00(this, &tKey));
    Entry_141145CA0** ppFirst = pList->ppEntries;
    Entry_141145CA0** ppLast = ppFirst + pList->nCount;
    Entry_141145CA0** ppIt = FindSame_141145CA0(ppFirst, ppLast, pNew);
    if (ppIt == ppLast)
        return false;
    Entry_141145CA0* pEntry = ppFirst[(int)(ppIt - ppFirst)];
    if (!pEntry)
        return false;
    if (pNew != pEntry)
    {
        pEntry->pVtbl->pSlot18(pEntry);
        sub_0000000141204150(pEntry, pNew);
    }
    return true;
}
