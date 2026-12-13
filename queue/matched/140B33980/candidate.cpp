extern "C" int __cdecl memcmp(const void* pBuf1, const void* pBuf2, unsigned long long nSize);

// Returns whether a 16-byte key is in a chained hash set: the bucket heads (+0x00), the keys (+0x08) and the
// chain links (+0x10) are index arrays ending in -1; the bucket count (+0x20) is a power of two.
struct Key140B33980
{
    unsigned int nData[4];       // 0x00

    bool operator==(const Key140B33980& tOther) const
    {
        return memcmp(nData, tOther.nData, sizeof(nData)) == 0;
    }
};

struct HashSet140B33980
{
    unsigned int* pBuckets;      // 0x00
    Key140B33980* pKeys;         // 0x08
    unsigned int* pNext;         // 0x10
    unsigned long long nCount;   // 0x18
    unsigned int nBucketCount;   // 0x20

    unsigned int Find(const Key140B33980& tKey) const
    {
        if (!pBuckets)
        {
            return 0xFFFFFFFF;
        }

        unsigned int nIndex = pBuckets[(nBucketCount - 1) & tKey.nData[0]];
        while (nIndex != 0xFFFFFFFF && !(pKeys[nIndex] == tKey))
        {
            nIndex = pNext[nIndex];
        }
        return nIndex;
    }
};

// 0x0000000140B33980
bool sub_0000000140B33980(const HashSet140B33980* pSet, const Key140B33980* pKey)
{
    return pSet->Find(*pKey) != 0xFFFFFFFF;
}
