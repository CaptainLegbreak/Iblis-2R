struct StringView_140618DA0
{
    const char* pData;                  // 0x00
    unsigned long long nSize;           // 0x08
};

struct Entry_140618DA0
{
    char pad0x00[0x18];
    unsigned short nFlags;              // 0x18
};

struct Array_140618DA0
{
    StringView_140618DA0* pData;        // 0x00
    unsigned long long nCount;          // 0x08
};

struct Flags_140618DA0
{
    unsigned short nFirst;              // 0x00
    unsigned short nSecond;             // 0x02
    unsigned short n04;                 // 0x04
    unsigned char n06;                  // 0x06
    unsigned char n07;                  // 0x07

    Flags_140618DA0() : nFirst(0), nSecond(0xFFFF), n04(0), n06(0xF), n07(0) {}
};

unsigned long long sub_0000000140064860(const void* key, unsigned long long len);   // 0x0000000140064860
Entry_140618DA0** sub_0000000140086090(unsigned long long nMask, Entry_140618DA0** ppBucket, const StringView_140618DA0* pKey);   // 0x0000000140086090

struct Registry_140618DA0
{
    char pad0x00[0x20];
    unsigned long long nBuckets;        // 0x20
    Entry_140618DA0** ppBuckets;        // 0x28

    unsigned short Find(StringView_140618DA0 tKey) const
    {
        unsigned short nFlags = 0;
        if (ppBuckets)
        {
            unsigned long long nHash = sub_0000000140064860(tKey.pData, tKey.nSize);
            unsigned long long nMask = nBuckets - 1;
            Entry_140618DA0** ppEntry = sub_0000000140086090(nMask, &ppBuckets[nHash & nMask], &tKey);
            if (*ppEntry)
                nFlags = (*ppEntry)->nFlags;
        }
        return nFlags;
    }

    Flags_140618DA0 sub_0000000140618DA0(const Array_140618DA0& tFirst, const Array_140618DA0& tSecond, unsigned char nMode) const;
};

// Combines the flags of every named entry in each list.
// 0x0000000140618DA0
Flags_140618DA0 Registry_140618DA0::sub_0000000140618DA0(const Array_140618DA0& tFirst, const Array_140618DA0& tSecond, unsigned char nMode) const
{
    Flags_140618DA0 tFlags;
    for (unsigned long long i = 0; i < tFirst.nCount; ++i)
        tFlags.nFirst |= Find(tFirst.pData[i]);
    tFlags.nSecond = 0;
    for (unsigned long long i = 0; i < tSecond.nCount; ++i)
        tFlags.nSecond |= Find(tSecond.pData[i]);
    tFlags.n06 = nMode;
    return tFlags;
}
