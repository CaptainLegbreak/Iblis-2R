extern "C" int memcmp(const void* pA, const void* pB, unsigned long long nSize);
#pragma intrinsic(memcmp)
struct HashState_140B51830
{
    unsigned long long nBits;        // +0x00
    unsigned int aState[4];          // +0x08
    unsigned int nBuffered;          // +0x18
    unsigned char aBlock[64];        // +0x1C
};
void sub_0000000140B515C0(HashState_140B51830* pState, const unsigned char* pBlock);   // 0x0000000140B515C0
void sub_0000000140B51830(HashState_140B51830* pState, const unsigned char* pData, unsigned long long nSize);   // 0x0000000140B51830

inline void Md5_140AF18B0(unsigned int* pDigest, const unsigned char* pData, unsigned long long nSize)
{
    HashState_140B51830 tState;
    tState.aState[0] = 0x67452301;
    tState.aState[1] = 0xEFCDAB89;
    tState.aState[2] = 0x98BADCFE;
    tState.aState[3] = 0x10325476;
    tState.nBuffered = 0;
    tState.nBits = 0;
    sub_0000000140B51830(&tState, pData, nSize);

    unsigned int nIndex = tState.nBuffered;
    tState.nBits += nIndex * 8;
    tState.aBlock[nIndex] = 0x80;
    ++tState.nBuffered;
    if (tState.nBuffered > 56)
    {
        while (tState.nBuffered < 64)
            tState.aBlock[tState.nBuffered++] = 0;
        sub_0000000140B515C0(&tState, tState.aBlock);
        tState.nBuffered = 0;
    }
    while (tState.nBuffered < 56)
        tState.aBlock[tState.nBuffered++] = 0;
    *(unsigned long long*)&tState.aBlock[56] = tState.nBits;
    sub_0000000140B515C0(&tState, tState.aBlock);
    pDigest[0] = tState.aState[0];
    pDigest[1] = tState.aState[1];
    pDigest[2] = tState.aState[2];
    pDigest[3] = tState.aState[3];
}

struct Digest_140AF18B0
{
    unsigned int a[4];
};
struct Words_140AF18B0
{
    unsigned int nA, nB, nC, nD;
};
#pragma pack(push, 4)
struct Header_140AF18B0
{
    unsigned int nMagic;                    // 0x00
    Digest_140AF18B0 tDigest;               // 0x04
};
#pragma pack(pop)

// Checks a block's MD5: clears the stored digest, hashes the whole block and compares with the stored value.
// 0x0000000140AF18B0
bool sub_0000000140AF18B0(Header_140AF18B0* pHeader, unsigned long long nSize)
{
    Digest_140AF18B0 tExpected = pHeader->tDigest;
    pHeader->tDigest = Digest_140AF18B0{};
    Words_140AF18B0 tActual;
    Md5_140AF18B0(&tActual.nA, reinterpret_cast<const unsigned char*>(pHeader), nSize);
    return memcmp(&tExpected, &tActual, 16) == 0;
}
