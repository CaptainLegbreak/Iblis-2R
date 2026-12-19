// Orders two 16-byte keys of the table by index: first by a 4-bit fold of the XOR of their first nine bytes, then
// by their bytes.
extern "C" int __cdecl memcmp(const void* pA, const void* pB, unsigned long long nSize);

struct Key_0000000140B67310
{
    unsigned char aBytes[16];
};

struct Keys_0000000140B67310
{
    Key_0000000140B67310* pData;
};

struct Less_0000000140B67310
{
    Keys_0000000140B67310* pKeys;
};

static __forceinline unsigned int Bucket_0000000140B67310(const Key_0000000140B67310* pKey)
{
    const unsigned char* p = pKey->aBytes;
    unsigned int n = p[0] ^ p[1] ^ p[2] ^ p[3] ^ p[4] ^ p[5] ^ p[6] ^ p[7] ^ p[8];
    return (n ^ (n >> 4)) & 0xF;
}

// 0x0000000140B67310
bool sub_0000000140B67310(Less_0000000140B67310* pThis, unsigned int nA, unsigned int nB)
{
    const Keys_0000000140B67310& tKeys = *pThis->pKeys;
    unsigned int nBucketA = Bucket_0000000140B67310(&tKeys.pData[nA]);
    unsigned int nBucketB = Bucket_0000000140B67310(&tKeys.pData[nB]);
    if (nBucketA < nBucketB)
        return true;
    if (nBucketA > nBucketB)
        return false;
    return memcmp(&tKeys.pData[nA], &tKeys.pData[nB], sizeof(Key_0000000140B67310)) < 0;
}
