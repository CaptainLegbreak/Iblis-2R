// Looks up this object's entry for the current key and, when the entry is enabled and the text is valid UTF-8,
// hands the text on to the entry's middleware sink with the owner's id.
bool sub_0000000141128550(const unsigned char* pText);   // 0x0000000141128550

struct Sink_141139A50;
bool sub_0000000141139A50(Sink_141139A50* pSink, const unsigned char** ppText, void* pContext, unsigned long long nUnused, int nId);   // 0x0000000141139A50

extern unsigned long long g_000000014199CD18;   // 0x000000014199CD18

struct Owner_140C173C0
{
    char pad00[0xAC];
    int nId;                                    // 0xAC
};

struct Entry_140C173C0
{
    char pad00[0x08];
    Owner_140C173C0* pOwner;                    // 0x08
    char pad10[0x30];
    Sink_141139A50* pSink;                      // 0x40
    char pad48[0x08];
    bool bEnabled;                              // 0x50
};

struct Node_140C173C0
{
    Node_140C173C0* pNext;                      // 0x00
    unsigned long long nKey;                    // 0x08
    Entry_140C173C0* pEntry;                    // 0x10
};

struct Map_140C173C0
{
    char pad00[0x38];
    unsigned long long nBuckets;                // 0x38
    Node_140C173C0** pBuckets;                  // 0x40

    static unsigned long long Hash(unsigned long long k)
    {
        k ^= k >> 33;
        k *= 0xFF51AFD7ED558CCDull;
        k ^= k >> 33;
        k *= 0xC4CEB9FE1A85EC53ull;
        k ^= k >> 33;
        return k;
    }

    Entry_140C173C0* Get(unsigned long long nKey) const
    {
        Node_140C173C0* pNode = pBuckets[Hash(nKey) & (nBuckets - 1)];
        for (;;)
        {
            if (nKey == pNode->nKey)
                break;
            pNode = pNode->pNext;
        }
        return pNode->pEntry;
    }
};

struct Object_140C173C0
{
    char pad0000[0x70C8];
    Map_140C173C0* pMap;                        // 0x70C8
};

// 0x0000000140C173C0
bool sub_0000000140C173C0(Object_140C173C0* pThis, const unsigned char** ppText, void* pContext)
{
    Map_140C173C0* pMap = pThis->pMap;
    if (!pMap)
        return false;
    Entry_140C173C0* pEntry = pMap->Get(g_000000014199CD18);
    bool bResult = false;
    unsigned long long nUnused;
    if (pEntry->bEnabled && sub_0000000141128550(*ppText))
        bResult = sub_0000000141139A50(pEntry->pSink, ppText, pContext, nUnused, pEntry->pOwner->nId);
    return bResult;
}
