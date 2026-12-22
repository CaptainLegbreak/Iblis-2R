extern "C" void* memcpy(void* pDest, const void* pSrc, unsigned long long nSize);

struct Arg2_1406269F0
{
    unsigned long long value;
    Arg2_1406269F0(const Arg2_1406269F0& other) : value(other.value) {}
};

// A JSON value: short strings live in place (flag 0x1000), others behind a 48-bit pointer.
struct Value_140621690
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
Value_140621690* sub_0000000140111940(unsigned long long nObject, const char* szName);   // 0x0000000140111940

struct Asset_140621690;
void sub_0000000140642DF0(Asset_140621690* pAsset);   // 0x0000000140642DF0
// iblis: differs the release takes the asset
struct Registry_1406156B0
{
    char pad0000[0x1570];
    char aLoader[8];                        // 0x1570
};
Registry_1406156B0* sub_00000001406156B0();   // 0x00000001406156B0
struct Owned_140621690
{
    Asset_140621690* pAsset;
};
Owned_140621690* sub_000000014062B410(void* pLoader, Owned_140621690* pResult, const char* szFile);   // 0x000000014062B410

struct Arg1_1406269F0
{
    char pad00[0x4F];
    unsigned char nState;                   // 0x4F
    Asset_140621690* pAsset;                // 0x50
    char pad58[2];
    unsigned short nKind;                   // 0x5A
    char pad5C[4];
    char szFile[0x9B];                      // 0x60
};

// Script setter: takes the "filename" field, copies it (at most 0x9A characters), loads the asset it names and keeps
// it, then marks the component's kind and state.
// 0x0000000140621690
void sub_0000000140621690(Arg1_1406269F0* pThis, Arg2_1406269F0 tArgs)
{
    const char* szName = sub_0000000140111940(tArgs.value, "filename")->GetString();
    unsigned long long nLength = (unsigned long long)-1;
    do
        ++nLength;
    while (szName[nLength]);
    unsigned long long nCopy = nLength < 0x9A ? nLength : 0x9A;
    memcpy(pThis->szFile, szName, nCopy);
    pThis->szFile[nCopy] = 0;
    Owned_140621690 tLoaded;
    Owned_140621690* pLoaded = sub_000000014062B410(sub_00000001406156B0()->aLoader, &tLoaded, pThis->szFile);
    if (pThis->pAsset)
        sub_0000000140642DF0(pThis->pAsset);
    pThis->pAsset = pLoaded->pAsset;
    pLoaded->pAsset = 0;
    if (tLoaded.pAsset)
        sub_0000000140642DF0(tLoaded.pAsset);
    pThis->nKind = 5;
    pThis->nState = 3;
}
