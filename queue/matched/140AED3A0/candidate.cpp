// Orders two 16-byte keys of the table by index: first by a 4-bit fold of the XOR of their first nine bytes, then
// by their bytes.
extern "C" int __cdecl memcmp(const void* pA, const void* pB, unsigned long long nSize);

struct Key_0000000140AED3A0
{
    unsigned char aBytes[16];
};

struct Keys_0000000140AED3A0
{
    Key_0000000140AED3A0* pData;
};

struct Less_0000000140AED3A0
{
    Keys_0000000140AED3A0* pKeys;
};

static __forceinline unsigned int Bucket_0000000140AED3A0(const Key_0000000140AED3A0* pKey)
{
    const unsigned char* p = pKey->aBytes;
    unsigned int n = p[0] ^ p[1] ^ p[2] ^ p[3] ^ p[4] ^ p[5] ^ p[6] ^ p[7] ^ p[8];
    return (n ^ (n >> 4)) & 0xF;
}

// 0x0000000140AED3A0
bool sub_0000000140AED3A0(Less_0000000140AED3A0* pThis, unsigned int nA, unsigned int nB)
{
    const Keys_0000000140AED3A0& tKeys = *pThis->pKeys;
    unsigned int nBucketA = Bucket_0000000140AED3A0(&tKeys.pData[nA]);
    unsigned int nBucketB = Bucket_0000000140AED3A0(&tKeys.pData[nB]);
    if (nBucketA < nBucketB)
        return true;
    if (nBucketA > nBucketB)
        return false;
    return memcmp(&tKeys.pData[nA], &tKeys.pData[nB], sizeof(Key_0000000140AED3A0)) < 0;
}
