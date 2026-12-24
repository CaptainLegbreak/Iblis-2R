// Looks up this object's entry for the current key and, when the entry is enabled and the text is valid UTF-8,
// hands the text on to the entry's middleware sink with the owner's id.
bool sub_00000001410A3E20(const unsigned char* pText);   // 0x00000001410A3E20

struct Sink_1410B5410;
bool sub_00000001410B5410(Sink_1410B5410* pSink, const unsigned char** ppText, void* pContext, unsigned long long nUnused, int nId);   // 0x00000001410B5410

extern unsigned long long g_00000001418ADF78;   // 0x00000001418ADF78

struct Owner_140B9C6F0
{
    char pad00[0xAC];
    int nId;                                    // 0xAC
};

struct Entry_140B9C6F0
{
    char pad00[0x08];
    Owner_140B9C6F0* pOwner;                    // 0x08
    char pad10[0x30];
    Sink_1410B5410* pSink;                      // 0x40
    char pad48[0x08];
    bool bEnabled;                              // 0x50
};

struct Node_140B9C6F0
{
    Node_140B9C6F0* pNext;                      // 0x00
    unsigned long long nKey;                    // 0x08
    Entry_140B9C6F0* pEntry;                    // 0x10
};

struct Map_140B9C6F0
{
    char pad00[0x38];
    unsigned long long nBuckets;                // 0x38
    Node_140B9C6F0** pBuckets;                  // 0x40

    static unsigned long long Hash(unsigned long long k)
    {
        k ^= k >> 33;
        k *= 0xFF51AFD7ED558CCDull;
        k ^= k >> 33;
        k *= 0xC4CEB9FE1A85EC53ull;
        k ^= k >> 33;
        return k;
    }

    Entry_140B9C6F0* Get(unsigned long long nKey) const
    {
        Node_140B9C6F0* pNode = pBuckets[Hash(nKey) & (nBuckets - 1)];
        for (;;)
        {
            if (nKey == pNode->nKey)
                break;
            pNode = pNode->pNext;
        }
        return pNode->pEntry;
    }
};

struct Object_140B9C6F0
{
    char pad0000[0x70C8];
    Map_140B9C6F0* pMap;                        // 0x70C8
};

// 0x0000000140B9C6F0
bool sub_0000000140B9C6F0(Object_140B9C6F0* pThis, const unsigned char** ppText, void* pContext)
{
    Map_140B9C6F0* pMap = pThis->pMap;
    if (!pMap)
        return false;
    Entry_140B9C6F0* pEntry = pMap->Get(g_00000001418ADF78);
    bool bResult = false;
    unsigned long long nUnused;
    if (pEntry->bEnabled && sub_00000001410A3E20(*ppText))
        bResult = sub_00000001410B5410(pEntry->pSink, ppText, pContext, nUnused, pEntry->pOwner->nId);
    return bResult;
}
