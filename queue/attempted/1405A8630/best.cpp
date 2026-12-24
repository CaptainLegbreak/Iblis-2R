// Looks up a two-short key in a hash map; inserts a new entry and sets its transform parameters on a miss.

struct Key_1405A8630
{
    unsigned short nA;
    unsigned short nB;
};

struct Node_1405A8630
{
    Node_1405A8630* pNext;                  // 0x00
    unsigned int nKey;                      // 0x08
    char pad0C[4];                          // 0x0C
    char tValue;                            // 0x10
};

struct Map_1405A8630
{
    unsigned long long nBuckets;            // 0x00
    Node_1405A8630** ppBuckets;             // 0x08
    unsigned long long nSize;               // 0x10
};

struct Owner_1405A8630
{
    char pad00[0xA0];
    Map_1405A8630 tMapA0;                   // 0xA0
};

struct Params_1405A8630
{
    float f0;
    float f1;
    float f2;
    float f3;
};

void* sub_00000001405AC170(Map_1405A8630* pMap, const Key_1405A8630* pKey);   // 0x00000001405AC170
void sub_00000001406FEF10(void* pValue, float fY, Params_1405A8630 tParams);   // 0x00000001406FEF10

// 0x00000001405A8630
void* sub_00000001405A8630(Owner_1405A8630* pThis, unsigned short nA, unsigned short nB)
{
    Key_1405A8630 tKey;
    tKey.nA = nA;
    tKey.nB = nB;
    Map_1405A8630* pMap = &pThis->tMapA0;
    Node_1405A8630** ppBuckets = pMap->ppBuckets;
    if (ppBuckets)
    {
        unsigned int nKey = *reinterpret_cast<unsigned int*>(&tKey);
        unsigned long long nHash = nKey;
        nHash *= 0xff51afd7ed558ccdull;
        nHash ^= nHash >> 33;
        nHash *= 0xc4ceb9fe1a85ec53ull;
        nHash ^= nHash >> 33;
        Node_1405A8630** ppSlot = &ppBuckets[nHash & (pMap->nBuckets - 1)];
        for (Node_1405A8630* pNode = *ppSlot; pNode; pNode = pNode->pNext)
        {
            if (nKey == pNode->nKey)
                break;
            ppSlot = &pNode->pNext;
        }
        if (*ppSlot)
            return &(*ppSlot)->tValue;
    }

    void* pValue = sub_00000001405AC170(pMap, &tKey);
    float fX = (float)(int)nA * 10.0f * 0.5f * 1.3f;
    float fY = (float)(int)nB * 10.0f * 0.5f * 1.3f;
    Params_1405A8630 tParams;
    tParams.f1 = 10.0f;
    tParams.f0 = fX;
    tParams.f3 = 0.0f;
    tParams.f2 = fY;
    sub_00000001406FEF10(pValue, fY, tParams);
    return pValue;
}
