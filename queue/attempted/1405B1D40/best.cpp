extern "C" void* memcpy(void* pDest, const void* pSrc, unsigned long long nSize);

struct Arg2_1405B70A0
{
    unsigned long long value;
    Arg2_1405B70A0(const Arg2_1405B70A0& other) : value(other.value) {}
};

// A JSON value: short strings live in place (flag 0x1000), others behind a 48-bit pointer.
struct Value_1405B1D40
{
    char aData[8];                          // 0x00
    unsigned long long nPointer;            // 0x08 (the flags in the top 16 bits)

    const char* GetString() const
    {
        if (reinterpret_cast<const unsigned short*>(this)[7] & 0x1000)
            return aData;
        return reinterpret_cast<const char*>(nPointer & 0xFFFFFFFFFFFFull);
    }
};
Value_1405B1D40* sub_00000001400F2590(unsigned long long nObject, const char* szName);   // 0x00000001400F2590

struct Asset_1405B1D40;
void sub_00000001405D3480(Asset_1405B1D40* pAsset);   // 0x00000001405D3480
// iblis: differs the release takes the asset
struct Registry_1405A66C0
{
    char pad0000[0x1570];
    char aLoader[8];                        // 0x1570
};
Registry_1405A66C0* sub_00000001405A66C0();   // 0x00000001405A66C0
struct Owned_1405B1D40
{
    Asset_1405B1D40* pAsset;
};
Owned_1405B1D40* sub_00000001405BBAA0(void* pLoader, Owned_1405B1D40* pResult, const char* szFile);   // 0x00000001405BBAA0

struct Arg1_1405B70A0
{
    char pad00[0x4F];
    unsigned char nState;                   // 0x4F
    Asset_1405B1D40* pAsset;                // 0x50
    char pad58[2];
    unsigned short nKind;                   // 0x5A
    char pad5C[4];
    char szFile[0x9B];                      // 0x60
};

// Script setter: takes the "filename" field, copies it (at most 0x9A characters), loads the asset it names and keeps
// it, then marks the component's kind and state.
// 0x00000001405B1D40
void sub_00000001405B1D40(Arg1_1405B70A0* pThis, Arg2_1405B70A0 tArgs)
{
    const char* szName = sub_00000001400F2590(tArgs.value, "filename")->GetString();
    unsigned long long nLength = (unsigned long long)-1;
    do
        ++nLength;
    while (szName[nLength]);
    unsigned long long nCopy = nLength < 0x9A ? nLength : 0x9A;
    memcpy(pThis->szFile, szName, nCopy);
    pThis->szFile[nCopy] = 0;
    Owned_1405B1D40 tLoaded;
    Owned_1405B1D40* pLoaded = sub_00000001405BBAA0(sub_00000001405A66C0()->aLoader, &tLoaded, pThis->szFile);
    if (pThis->pAsset)
        sub_00000001405D3480(pThis->pAsset);
    pThis->pAsset = pLoaded->pAsset;
    pLoaded->pAsset = 0;
    if (tLoaded.pAsset)
        sub_00000001405D3480(tLoaded.pAsset);
    pThis->nKind = 5;
    pThis->nState = 3;
}
