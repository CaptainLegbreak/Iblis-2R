// Looks up a two-short key in a hash map; inserts a new entry and sets its transform parameters on a miss.

struct Key_140617620
{
    unsigned short nA;
    unsigned short nB;
};

struct Node_140617620
{
    Node_140617620* pNext;                  // 0x00
    unsigned int nKey;                      // 0x08
    char pad0C[4];                          // 0x0C
    char tValue;                            // 0x10
};

struct Map_140617620
{
    unsigned long long nBuckets;            // 0x00
    Node_140617620** ppBuckets;             // 0x08
    unsigned long long nSize;               // 0x10
};

struct Owner_140617620
{
    char pad00[0xA0];
    Map_140617620 tMapA0;                   // 0xA0
};

struct Params_140617620
{
    float f0;
    float f1;
    float f2;
    float f3;
};

void* sub_000000014061B950(Map_140617620* pMap, const Key_140617620* pKey);   // 0x000000014061B950
void sub_000000014076EC10(void* pValue, float fY, Params_140617620 tParams);   // 0x000000014076EC10

// 0x0000000140617620
void* sub_0000000140617620(Owner_140617620* pThis, unsigned short nA, unsigned short nB)
{
    Key_140617620 tKey;
    tKey.nA = nA;
    tKey.nB = nB;
    Map_140617620* pMap = &pThis->tMapA0;
    Node_140617620** ppBuckets = pMap->ppBuckets;
    if (ppBuckets)
    {
        unsigned int nKey = *reinterpret_cast<unsigned int*>(&tKey);
        unsigned long long nHash = nKey;
        nHash *= 0xff51afd7ed558ccdull;
        nHash ^= nHash >> 33;
        nHash *= 0xc4ceb9fe1a85ec53ull;
        nHash ^= nHash >> 33;
        Node_140617620** ppSlot = &ppBuckets[nHash & (pMap->nBuckets - 1)];
        for (Node_140617620* pNode = *ppSlot; pNode; pNode = pNode->pNext)
        {
            if (nKey == pNode->nKey)
                break;
            ppSlot = &pNode->pNext;
        }
        if (*ppSlot)
            return &(*ppSlot)->tValue;
    }

    void* pValue = sub_000000014061B950(pMap, &tKey);
    float fX = (float)(int)nA * 10.0f * 0.5f * 1.3f;
    float fY = (float)(int)nB * 10.0f * 0.5f * 1.3f;
    Params_140617620 tParams;
    tParams.f1 = 10.0f;
    tParams.f0 = fX;
    tParams.f3 = 0.0f;
    tParams.f2 = fY;
    sub_000000014076EC10(pValue, fY, tParams);
    return pValue;
}
