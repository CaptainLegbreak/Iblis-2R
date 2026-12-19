// Checks that two optional strided arrays agree on one non-zero value: every element of the first array has
// that value or zero, and every element of the second (each a strided array whose values are summed) sums to
// that value or zero. Both arrays present is a mismatch; neither present agrees.
struct Strided_14092A4D0
{
    unsigned char* pData;                   // 0x00
    unsigned int nCount;                    // 0x08
    unsigned int nStride;                   // 0x0C
};

struct Leaf_14092A4D0
{
    unsigned char pad00[8];
    int nValue;                             // 0x08
};

struct Group_14092A4D0
{
    unsigned char pad00[8];
    Strided_14092A4D0 tLeaves;              // 0x08
};

struct Item_14092A4D0
{
    unsigned char pad00[0x10];
    int nValue;                             // 0x10
};

struct Pair_14092A4D0
{
    Strided_14092A4D0 tItems;               // 0x00
    Strided_14092A4D0 tGroups;              // 0x10
};

static __forceinline int SumGroup_14092A4D0(const Group_14092A4D0* pGroup)
{
    int nSum = 0;
    const unsigned char* pEnd = pGroup->tLeaves.pData + pGroup->tLeaves.nStride * pGroup->tLeaves.nCount;
    for (const unsigned char* p = pGroup->tLeaves.pData; p != pEnd; p += pGroup->tLeaves.nStride)
        nSum += reinterpret_cast<const Leaf_14092A4D0*>(p)->nValue;
    return nSum;
}

// 0x000000014092A4D0
bool sub_000000014092A4D0(const Pair_14092A4D0* pPair)
{
    const bool bItems = pPair->tItems.pData && pPair->tItems.nCount;
    const bool bGroups = pPair->tGroups.pData && pPair->tGroups.nCount;
    if (!bItems && !bGroups)
        return true;
    if (bItems == bGroups)
        return false;
    if (bItems)
    {
        const unsigned int nStride = pPair->tItems.nStride;
        unsigned char* pBegin = pPair->tItems.pData;
        unsigned char* pEnd = pBegin + nStride * pPair->tItems.nCount;
        int nValue = 0;
        for (unsigned char* p = pBegin; p != pEnd; p += nStride)
        {
            if (reinterpret_cast<Item_14092A4D0*>(p)->nValue)
            {
                nValue = reinterpret_cast<Item_14092A4D0*>(p)->nValue;
                break;
            }
        }
        for (unsigned char* p = pBegin; p != pEnd; p += nStride)
        {
            const int n = reinterpret_cast<Item_14092A4D0*>(p)->nValue;
            if (n != nValue && n)
                return false;
        }
    }
    if (bGroups)
    {
        const unsigned int nStride = pPair->tGroups.nStride;
        unsigned char* pBegin = pPair->tGroups.pData;
        unsigned char* pEnd = pBegin + nStride * pPair->tGroups.nCount;
        int nValue = 0;
        for (unsigned char* p = pBegin; p != pEnd; p += nStride)
        {
            nValue = SumGroup_14092A4D0(reinterpret_cast<Group_14092A4D0*>(p));
            if (nValue)
                break;
        }
        for (unsigned char* p = pBegin; p != pEnd; p += nStride)
        {
            const int n = SumGroup_14092A4D0(reinterpret_cast<Group_14092A4D0*>(p));
            if (n != nValue && n)
                return false;
        }
    }
    return true;
}
