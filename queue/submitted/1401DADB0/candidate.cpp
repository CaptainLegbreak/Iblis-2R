// Looks up a fixed key in the global registry and returns whether its object's flag at +8 is set.
struct Flag_14021BED0
{
    void* pVtbl;                            // 0x00
    bool bEnabled;                          // 0x08
};

struct Holder_14021BED0
{
    Flag_14021BED0* pFlag;                  // 0x00
};

struct Value_14021BED0
{
    char unk0x00[0x10];
    Holder_14021BED0* pHolder;              // 0x10
};

struct Node_14021BED0
{
    Node_14021BED0* pNext;                  // 0x00
    unsigned long long nKey;                // 0x08
    Value_14021BED0* pValue;                // 0x10
};

struct Registry_14021BED0
{
    unsigned long long nBuckets;            // 0x00
    Node_14021BED0** ppBuckets;             // 0x08
};

extern void* g_0000000141EF6918;   // 0x0000000141EF6918

inline Node_14021BED0** FindLink_14021BED0(Registry_14021BED0* pRegistry, unsigned long long nHash, unsigned long long nKey)
{
    Node_14021BED0** ppLink = &pRegistry->ppBuckets[(pRegistry->nBuckets - 1) & nHash];
    for (Node_14021BED0* pNode = *ppLink; pNode && pNode->nKey != nKey; pNode = pNode->pNext)
        ppLink = &pNode->pNext;
    return ppLink;
}

namespace
{
// The verified registry flag lookup, kept in this unit so the compiler knows which registers it leaves alone, as
// LTCG did.
// 0x000000014021BED0
__declspec(noinline) bool sub_000000014021BED0()
{
    Registry_14021BED0* pRegistry = static_cast<Registry_14021BED0*>(g_0000000141EF6918);
    if (!pRegistry->ppBuckets)
        return false;
    Node_14021BED0* pNode = *FindLink_14021BED0(pRegistry, 0xF171426DC91F2D97ULL, 0x825996A80BE4B12EULL);
    if (!pNode)
        return false;
    Flag_14021BED0* pFlag = pNode->pValue->pHolder->pFlag;
    return pFlag && pFlag->bEnabled;
}
}

inline int Max_1401DADB0(int nA, int nB)
{
    return nA <= nB ? nB : nA;
}

struct Owner_1401DADB0
{
    char _unk0x000[0x6A0];
    bool bColumns;                          // 0x6A0
    int nCount;                             // 0x6A4

    // A quarter of the count, rounded up and at least one, when columns are on, there are more than four entries
    // and the registry flag is off; else one.
    int GetGroups() const
    {
        if (bColumns && nCount > 4 && !sub_000000014021BED0())
            return Max_1401DADB0((nCount + 3) / 4, 1);
        return 1;
    }

    int GetLastGroup() const;
};

// The index of the owner's last column group.
// 0x00000001401DADB0
int Owner_1401DADB0::GetLastGroup() const
{
    return GetGroups() - 1;
}
