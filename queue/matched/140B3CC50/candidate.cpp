extern "C" int __cdecl memcmp(const void* pBuf1, const void* pBuf2, unsigned long long nSize);

struct Key_140B3CC50
{
    unsigned int nData[4];      // 0x00

    bool operator==(const Key_140B3CC50& tOther) const
    {
        return memcmp(nData, tOther.nData, sizeof(nData)) == 0;
    }
};

struct Entry_140B3CC50
{
    Key_140B3CC50 tKey;         // 0x00
    char pad10[0x28 - 0x10];
};

// A chained hash map: bucket heads (+0x08), entries (+0x10) and chain links (+0x18) end in -1; the bucket count
// (+0x28) is a power of two.
struct Map_140B3CC50
{
    void* p00;                  // 0x00
    unsigned int* pBuckets;     // 0x08
    Entry_140B3CC50* pEntries;  // 0x10
    unsigned int* pNext;        // 0x18
    unsigned long long nCount;  // 0x20
    unsigned int nBucketCount;  // 0x28

    Entry_140B3CC50* Find(const Key_140B3CC50& tKey)
    {
        if (!pBuckets)
            return nullptr;
        unsigned int nIndex = pBuckets[(nBucketCount - 1) & tKey.nData[0]];
        while (nIndex != 0xFFFFFFFF)
        {
            Entry_140B3CC50* pEntry = &pEntries[nIndex];
            if (pEntry->tKey == tKey)
                return pEntry;
            nIndex = pNext[nIndex];
        }
        return nullptr;
    }
};

struct Info_140B3CC50
{
    unsigned long long a;       // 0x00
    unsigned long long b;       // 0x08
    unsigned long long c;       // 0x10
    unsigned long long d;       // 0x18
    double e;                   // 0x20
};

// Looks the key up; when it is there, hands back an empty record and 0, otherwise 6.
// 0x0000000140B3CC50
unsigned char sub_0000000140B3CC50(Map_140B3CC50* pThis, const Key_140B3CC50* pKey, Info_140B3CC50* pInfo)
{
    Entry_140B3CC50* pFound = pThis->Find(*pKey);
    if (!pFound)
        return 6;
    *pInfo = Info_140B3CC50();
    return 0;
}
