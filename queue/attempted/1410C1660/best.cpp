// Replaces, in the list kept under a key, the entry whose two ids match the new message's, with the new message.
// Returns false when the key is not in the map or no entry matches.
#pragma pack(push, 4)
struct Message_00000001410F1350
{
    void** pVtbl;                               // 0x00
    void* p08;                                  // 0x08
    int n10;                                    // 0x10
    void* p14;                                  // 0x14  two fields cleared together
    int n1C;                                    // 0x1C

    unsigned int GetId() const { return *reinterpret_cast<const unsigned int*>(reinterpret_cast<const char*>(this) + 0x18); }
};
#pragma pack(pop)

inline unsigned long long Mix_1410C17C0(unsigned long long x)
{
    x ^= x >> 33;
    x *= 0xff51afd7ed558ccdULL;
    x ^= x >> 33;
    x *= 0xc4ceb9fe1a85ec53ULL;
    x ^= x >> 33;
    return x;
}
inline void Combine_1410C17C0(unsigned long long& nSeed, unsigned int n)
{
    nSeed ^= Mix_1410C17C0(n) + 0x9e3779b9u + (nSeed << 6) + (nSeed >> 2);
}
inline unsigned long long Hash_1410C17C0(const Message_00000001410F1350& tKey)
{
    unsigned long long nSeed = 0;
    Combine_1410C17C0(nSeed, tKey.GetId());
    return nSeed;
}

struct Node_1410C17C0
{
    Node_1410C17C0* pNext;                      // 0x00
    Message_00000001410F1350 tKey;              // 0x08
};

inline Node_1410C17C0** FindLink_1410C17C0(Node_1410C17C0** ppLink, const Message_00000001410F1350& tKey)
{
    Node_1410C17C0* pNode = *ppLink;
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
struct Ids_1410C1660
{
    char pad00[0x18];
    unsigned long long nLow;                    // 0x18
    unsigned long long nHigh;                   // 0x20
};

struct Entry_1410C1660;
struct EntryVtbl_1410C1660
{
    void* aSlots[3];
    void (*pSlot18)(Entry_1410C1660*);          // 0x18
};
struct Entry_1410C1660
{
    EntryVtbl_1410C1660* pVtbl;                 // 0x00
    char pad08[0x50 - 0x08];
    Ids_1410C1660* pIds;                        // 0x50
};

struct DefaultHolder_1410C1660
{
    char pad00[0x50];
    Ids_1410C1660* pIds;                        // 0x50
};
extern DefaultHolder_1410C1660* g_0000000141D20C18;   // 0x0000000141D20C18
// iblis: differs local holder view of the default instance pointer

__forceinline const Ids_1410C1660& Ids_1410C1660Of(const Entry_1410C1660* pEntry)
{
    const Ids_1410C1660* pIds = pEntry->pIds;
    if (!pIds)
        pIds = g_0000000141D20C18->pIds;
    return *pIds;
}

__forceinline Entry_1410C1660** FindSame_1410C1660(Entry_1410C1660** ppIt, Entry_1410C1660** ppLast, const Entry_1410C1660* pNew)
{
    for (; ppIt != ppLast; ++ppIt)
    {
        if (Ids_1410C1660Of(*ppIt).nHigh == Ids_1410C1660Of(pNew).nHigh
            && Ids_1410C1660Of(*ppIt).nLow == Ids_1410C1660Of(pNew).nLow)
            break;
    }
    return ppIt;
}

// The list kept under a key.
struct List_1410C1660
{
    Entry_1410C1660** ppEntries;                // 0x00
    int nCount;                                 // 0x08
};

struct Map_1410C17C0
{
    unsigned long long nBuckets;                // 0x00
    Node_1410C17C0** ppBuckets;                 // 0x08

    bool sub_00000001410C1660(const Message_00000001410F1350& tKey, Entry_1410C1660* pNew);
};
struct RepeatedPtrField_14109DE40;
RepeatedPtrField_14109DE40* sub_00000001410C17C0(Map_1410C17C0* pMap, const Message_00000001410F1350* pKey);   // 0x00000001410C17C0
void sub_000000014117F910(Entry_1410C1660* pDest, Entry_1410C1660* pSource);   // 0x000000014117F910

// 0x00000001410C1660
bool Map_1410C17C0::sub_00000001410C1660(const Message_00000001410F1350& tKey, Entry_1410C1660* pNew)
{
    if (!ppBuckets)
        return false;
    if (!*FindLink_1410C17C0(&ppBuckets[Hash_1410C17C0(tKey) & (nBuckets - 1)], tKey))
        return false;
    List_1410C1660* pList = reinterpret_cast<List_1410C1660*>(sub_00000001410C17C0(this, &tKey));
    Entry_1410C1660** ppFirst = pList->ppEntries;
    Entry_1410C1660** ppLast = ppFirst + pList->nCount;
    Entry_1410C1660** ppIt = FindSame_1410C1660(ppFirst, ppLast, pNew);
    if (ppIt == ppLast)
        return false;
    Entry_1410C1660* pEntry = ppFirst[(int)(ppIt - ppFirst)];
    if (!pEntry)
        return false;
    if (pNew != pEntry)
    {
        pEntry->pVtbl->pSlot18(pEntry);
        sub_000000014117F910(pEntry, pNew);
    }
    return true;
}
