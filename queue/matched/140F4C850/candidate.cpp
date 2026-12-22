// Source by chat 2r-7a4c (claude), released as a near miss; it matches since match.py learned more of what link-time code generation does.
// Sets the mixer's buffer multiplier: clamps the request to the configured range (1024..2048 until configured),
// resizes the main pool and, when its multiplier really changed, the two channel pools and the two extra pools.
// Returns whether anything changed.
struct PoolEntryStrc
{
    unsigned int nSize;                     // 0x00
    unsigned int n04;                       // 0x04
    unsigned int n08;                       // 0x08
};

struct PoolEntryListStrc
{
    PoolEntryStrc* pData;                   // 0x00
    unsigned int nCount;                    // 0x08
};

struct PoolItemStrc
{
    char pad00[0x14];
    unsigned int nMultiplier;               // 0x14
};

struct PoolItemListStrc
{
    PoolItemStrc** pData;                   // 0x00
    unsigned int nCount;                    // 0x08

    PoolItemStrc** begin() { return pData; }
    PoolItemStrc** end() { return pData + nCount; }
};

struct PoolStrc
{
    void* pVtable;                          // 0x00
    unsigned int nMultiplier;               // 0x08
    unsigned int nTotal;                    // 0x0C
    PoolEntryListStrc* pEntries;            // 0x10
    char pad18[0x38 - 0x18];
    PoolItemListStrc tItems;                // 0x38
    char tLock[0x28];                       // 0x48  CRITICAL_SECTION
    unsigned int nStale;                    // 0x70

    void sub_0000000140F6A260(unsigned int nMultiplierArg);   // 0x0000000140F6A260
};


struct Mixer_140F4C850
{
    char unk0x00[0xB8];
    int bConfigured;                        // 0xB8
    unsigned int nMinMultiplier;            // 0xBC
    unsigned int nMaxMultiplier;            // 0xC0
    char unkC4[0xD0 - 0xC4];
    PoolStrc atChannelPools[2];             // 0xD0
    char unk1C0[0x1C8 - 0x1C0];
    PoolStrc tMainPool;                     // 0x1C8
    PoolStrc tPool240;                      // 0x240
    PoolStrc tPool2B8;                      // 0x2B8

    bool SetMultiplier(unsigned int nMultiplier);
};

// 0x0000000140F4C850
bool Mixer_140F4C850::SetMultiplier(unsigned int nMultiplier)
{
    unsigned int nMin;
    unsigned int nMax;
    if (!bConfigured)
    {
        nMin = 0x400;
        nMax = 0x800;
        nMinMultiplier = nMin;
        nMaxMultiplier = nMax;
    }
    else
    {
        nMax = nMaxMultiplier;
        nMin = nMinMultiplier;
    }
    const unsigned int nClamped = nMultiplier < nMin ? nMin : (nMultiplier > nMax ? nMax : nMultiplier);
    const unsigned int nOld = tMainPool.nMultiplier;
    if (nClamped == nOld)
        return false;
    tMainPool.sub_0000000140F6A260(nClamped);
    const unsigned int nNew = tMainPool.nMultiplier;
    if (nNew == nOld)
        return false;
    for (int i = 0; i < 2; ++i)
        atChannelPools[i].sub_0000000140F6A260(nNew);
    tPool240.sub_0000000140F6A260(nClamped);
    tPool2B8.sub_0000000140F6A260(nClamped);
    return true;
}
