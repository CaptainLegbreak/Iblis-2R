int sub_0000000140D59830(void* pUnused, int nTimeUnit);   // 0x0000000140D59830
struct Source_140D5C0E0;
int sub_0000000140D80350(Source_140D5C0E0* pSource, int* pValue, int nTimeUnit);   // 0x0000000140D80350

struct Cache_140D5C0E0
{
    Source_140D5C0E0* pSource;              // 0x00
    char aUnk08[8];
    int nTimeUnit;                          // 0x10
    int nValue;                             // 0x14
};
struct Entries_140D5C0E0
{
    char aUnk00[8];
    int nCount;                             // 0x08
};
struct Track_140D5C0E0
{
    char aUnk00[8];
    Entries_140D5C0E0* pEntries;            // 0x08
    Cache_140D5C0E0* pCache;                // 0x10
};
struct Handle_140D5C0E0
{
    Track_140D5C0E0* pTrack;                // 0x00

    bool IsEmpty() const
    {
        Entries_140D5C0E0* pEntries = pTrack->pEntries;
        bool bEmpty;
        if (pEntries)
            bEmpty = pEntries->nCount == 0;
        else
            bEmpty = true;
        return bEmpty;
    }
};
struct Player_140D5C0E0;
typedef bool (*IsLive_140D5C0E0)(Player_140D5C0E0* pThis, Handle_140D5C0E0* pHandle);
struct Player_140D5C0E0
{
    void** pVtbl;                           // 0x00
};

inline bool Read_140D5C0E0(Player_140D5C0E0* pThis, Handle_140D5C0E0* pHandle, int* pValue, int nTimeUnit)
{
    Cache_140D5C0E0* pCache = pHandle->pTrack->pCache;
    if (!pCache)
        return false;
    int nUnit = sub_0000000140D59830(pThis, nTimeUnit);
    IsLive_140D5C0E0 pfnIsLive = reinterpret_cast<IsLive_140D5C0E0>(pThis->pVtbl[0x1B0 / 8]);
    if (!pfnIsLive(pThis, pHandle))
    {
        if (nUnit != pCache->nTimeUnit)
            return false;
        *pValue = pCache->nValue;
        return true;
    }
    int nError = sub_0000000140D80350(pCache->pSource, pValue, nUnit);
    if (!nError)
    {
        pCache->nValue = *pValue;
        pCache->nTimeUnit = nUnit;
    }
    return !nError;
}

// Reads a track's value in the given time unit: a live track is read from its source and the result cached, a
// still one answers from the cache when the cached unit matches. False for an empty or uncached track.
// 0x0000000140D5C0E0
bool sub_0000000140D5C0E0(Player_140D5C0E0* pThis, Handle_140D5C0E0* pHandle, int* pValue, int nTimeUnit)
{
    if (!pHandle->pTrack || pHandle->IsEmpty())
        return false;
    return Read_140D5C0E0(pThis, pHandle, pValue, nTimeUnit);
}
