// Looks up a fixed key in the global registry and returns whether its object's flag at +8 is set.
struct Flag_1401D87B0
{
    void* pVtbl;                            // 0x00
    bool bEnabled;                          // 0x08
};

struct Holder_1401D87B0
{
    Flag_1401D87B0* pFlag;                  // 0x00
};

struct Value_1401D87B0
{
    char unk0x00[0x10];
    Holder_1401D87B0* pHolder;              // 0x10
};

struct Node_1401D87B0
{
    Node_1401D87B0* pNext;                  // 0x00
    unsigned long long nKey;                // 0x08
    Value_1401D87B0* pValue;                // 0x10
};

struct Registry_1401D87B0
{
    unsigned long long nBuckets;            // 0x00
    Node_1401D87B0** ppBuckets;             // 0x08
};

extern void* g_0000000141E076B0;   // 0x0000000141E076B0

inline Node_1401D87B0** FindLink_1401D87B0(Registry_1401D87B0* pRegistry, unsigned long long nHash, unsigned long long nKey)
{
    Node_1401D87B0** ppLink = &pRegistry->ppBuckets[(pRegistry->nBuckets - 1) & nHash];
    for (Node_1401D87B0* pNode = *ppLink; pNode && pNode->nKey != nKey; pNode = pNode->pNext)
        ppLink = &pNode->pNext;
    return ppLink;
}

namespace
{
// The verified registry flag lookup, kept in this unit so the compiler knows which registers it leaves alone, as
// LTCG did.
// 0x00000001401D87B0
__declspec(noinline) bool sub_00000001401D87B0()
{
    Registry_1401D87B0* pRegistry = static_cast<Registry_1401D87B0*>(g_0000000141E076B0);
    if (!pRegistry->ppBuckets)
        return false;
    Node_1401D87B0* pNode = *FindLink_1401D87B0(pRegistry, 0xF171426DC91F2D97ULL, 0x825996A80BE4B12EULL);
    if (!pNode)
        return false;
    Flag_1401D87B0* pFlag = pNode->pValue->pHolder->pFlag;
    return pFlag && pFlag->bEnabled;
}
}

inline int Max_14019A030(int nA, int nB)
{
    return nA <= nB ? nB : nA;
}

struct Size_14019A030
{
    int nWidth;
    int nHeight;

    Size_14019A030(int nNewWidth, int nNewHeight) : nWidth(nNewWidth), nHeight(nNewHeight) {}
};

struct Owner_14019A030
{
    char _unk0x000[0x6A0];
    bool bColumns;                          // 0x6A0
    int nCount;                             // 0x6A4

    // A quarter of the count, rounded up and at least one, when columns are on, there are more than four entries
    // and the registry flag is off; else one.
    int GetGroups() const
    {
        if (bColumns && nCount > 4 && !sub_00000001401D87B0())
            return Max_14019A030((nCount + 3) / 4, 1);
        return 1;
    }

    Size_14019A030 GetGrid() const;
};

// The grid for the owner's entries: four columns per group, one row.
// 0x000000014019A030
Size_14019A030 Owner_14019A030::GetGrid() const
{
    return Size_14019A030(GetGroups() * 4, 1);
}
