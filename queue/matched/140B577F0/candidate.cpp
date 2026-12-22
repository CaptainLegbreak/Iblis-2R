extern "C" int __cdecl memcmp(const void* pLeft, const void* pRight, unsigned long long nSize);
#pragma intrinsic(memcmp)

struct HashState_140BCBBD0
{
    unsigned long long nBits;        // +0x00
    unsigned int aState[4];          // +0x08
    unsigned int nBuffered;          // +0x18
    unsigned char aBlock[64];        // +0x1C
};
void sub_0000000140B18EA0(unsigned int* pDigest, const unsigned char* pData, unsigned long long nSize);   // 0x0000000140B18EA0
void sub_0000000140BCBBD0(HashState_140BCBBD0* pState, const unsigned char* pData, unsigned long long nSize);   // 0x0000000140BCBBD0
void sub_0000000140BCBCA0(HashState_140BCBBD0* pState, unsigned int* pDigest);   // 0x0000000140BCBCA0
void sub_0000000140BD1C10(const char* szChannel, int nLevel, const char* szWhere, int nFlags, const char* szFormat, ...);   // 0x0000000140BD1C10

struct Md5_140B577F0
{
    unsigned long long aWords[2];

    bool operator==(const Md5_140B577F0& tOther) const { return memcmp(this, &tOther, sizeof(*this)) == 0; }
    bool operator!=(const Md5_140B577F0& tOther) const { return !(*this == tOther); }
};

// The footer of a CDN index file.
struct IndexFooter_140B577F0
{
    Md5_140B577F0 tKey;                 // 0x00: expected hash of the footer
    unsigned char aTocHash[8];          // 0x10
    unsigned char nVersion;             // 0x18
    unsigned char aFields[6];           // 0x19
    unsigned char nChecksumSize;        // 0x1F
    unsigned char aRest[0x48 - 0x20];
    const unsigned char* pData;         // 0x48
};

inline Md5_140B577F0 Hash_140B577F0(const unsigned char* pData, unsigned long long nSize)
{
    Md5_140B577F0 tDigest;
    sub_0000000140B18EA0((unsigned int*)&tDigest, pData, nSize);
    return tDigest;
}

inline Md5_140B577F0 Final_140B577F0(HashState_140BCBBD0* pState)
{
    Md5_140B577F0 tDigest;
    sub_0000000140BCBCA0(pState, (unsigned int*)&tDigest);
    return tDigest;
}

// Checks a CDN index: the table of contents against its checksum, then the footer against the key it was named by.
// 0x0000000140B577F0
unsigned char sub_0000000140B577F0(IndexFooter_140B577F0* pFooter, int nFooterOffset)
{
    const unsigned char* pChecksum = pFooter->pData + (unsigned int)(nFooterOffset - pFooter->nChecksumSize);
    Md5_140B577F0 tDigest = Hash_140B577F0(pFooter->pData, (unsigned int)(nFooterOffset - pFooter->nChecksumSize));
    if (memcmp(&tDigest, pChecksum, pFooter->nChecksumSize) != 0)
        return 8;
    HashState_140BCBBD0 tState;
    tState.aState[0] = 0x67452301;
    tState.aState[1] = 0xEFCDAB89;
    tState.aState[2] = 0x98BADCFE;
    tState.aState[3] = 0x10325476;
    tState.nBuffered = 0;
    tState.nBits = 0;
    sub_0000000140BCBBD0(&tState, pChecksum, pFooter->nChecksumSize);
    sub_0000000140BCBBD0(&tState, &pFooter->nVersion, 0x14);
    const Md5_140B577F0 tComputed = Final_140B577F0(&tState);
    if (pFooter->tKey == tComputed)
        return 0;
    sub_0000000140BD1C10("tact", 4, "<>", 0, "CDN Index data does not match key.");
    return 8;
}
