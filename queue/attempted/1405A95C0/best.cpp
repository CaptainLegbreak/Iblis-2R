struct StringView_1405A95C0
{
    const char* pData;                  // 0x00
    unsigned long long nSize;           // 0x08
};

struct Entry_1405A95C0
{
    char pad0x00[0x18];
    unsigned short nFlags;              // 0x18
};

struct Array_1405A95C0
{
    StringView_1405A95C0* pData;        // 0x00
    unsigned long long nCount;          // 0x08
};

struct Flags_1405A95C0
{
    unsigned short nFirst;              // 0x00
    unsigned short nSecond;             // 0x02
    unsigned short n04;                 // 0x04
    unsigned char n06;                  // 0x06
    unsigned char n07;                  // 0x07

    Flags_1405A95C0() : nFirst(0), nSecond(0xFFFF), n04(0), n06(0xF), n07(0) {}
};

unsigned long long sub_000000014005F960(const void* key, unsigned long long len);   // 0x000000014005F960
Entry_1405A95C0** sub_0000000140077380(unsigned long long nMask, Entry_1405A95C0** ppBucket, const StringView_1405A95C0* pKey);   // 0x0000000140077380

struct Registry_1405A95C0
{
    char pad0x00[0x20];
    unsigned long long nBuckets;        // 0x20
    Entry_1405A95C0** ppBuckets;        // 0x28

    unsigned short Find(StringView_1405A95C0 tKey) const
    {
        unsigned short nFlags = 0;
        if (ppBuckets)
        {
            unsigned long long nHash = sub_000000014005F960(tKey.pData, tKey.nSize);
            unsigned long long nMask = nBuckets - 1;
            Entry_1405A95C0** ppEntry = sub_0000000140077380(nMask, &ppBuckets[nHash & nMask], &tKey);
            if (*ppEntry)
                nFlags = (*ppEntry)->nFlags;
        }
        return nFlags;
    }

    Flags_1405A95C0 sub_00000001405A95C0(const Array_1405A95C0& tFirst, const Array_1405A95C0& tSecond, unsigned char nMode) const;
};

// Combines the flags of every named entry in each list.
// 0x00000001405A95C0
Flags_1405A95C0 Registry_1405A95C0::sub_00000001405A95C0(const Array_1405A95C0& tFirst, const Array_1405A95C0& tSecond, unsigned char nMode) const
{
    Flags_1405A95C0 tFlags;
    for (unsigned long long i = 0; i < tFirst.nCount; ++i)
        tFlags.nFirst |= Find(tFirst.pData[i]);
    tFlags.nSecond = 0;
    for (unsigned long long i = 0; i < tSecond.nCount; ++i)
        tFlags.nSecond |= Find(tSecond.pData[i]);
    tFlags.n06 = nMode;
    return tFlags;
}
