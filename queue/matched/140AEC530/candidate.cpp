// Picks one of 16 buckets from a 9-byte key (its bytes xored, folded, plus a salt); in some states it first offers
// the key to 0x140AF8CB0, then hands it to the bucket.
struct Worker_140AF3B10
{
    int sub_0000000140AF3BA0(void* pArg1, void* pArg2);   // 0x0000000140AF3BA0
    unsigned char aData[0x78];
};
struct Config_140AEC530
{
    unsigned char pad00[0x110];
    unsigned int aBucketValue[16];          // 0x110
};
struct Owner_140AEC530
{
    unsigned char pad00[0x38];
    int nState;                             // 0x38
    unsigned char pad3C[0x60 - 0x3C];
    Config_140AEC530* pConfig;              // 0x60
    unsigned char pad68[0xB0 - 0x68];
    unsigned char aFilter[0x1C8 - 0xB0];    // 0xB0
    Worker_140AF3B10 aBuckets[16];          // 0x1C8
};
struct Tables_140AF8CB0;
int sub_0000000140AF8CB0(Tables_140AF8CB0* pThis, unsigned int nTable, unsigned int nVersion, Worker_140AF3B10* pBucket);   // 0x0000000140AF8CB0

// 0x0000000140AEC530
int sub_0000000140AEC530(Owner_140AEC530* pOwner, const unsigned char* pKey, unsigned char nSalt, void* pContext)
{
    unsigned int nHash = pKey[8] ^ pKey[7] ^ pKey[6] ^ pKey[5] ^ pKey[4] ^ pKey[3] ^ pKey[2] ^ pKey[1] ^ pKey[0];
    unsigned int nBucket = (((nHash >> 4) ^ nHash) + nSalt) & 0xF;
    int nState = pOwner->nState;
    if (((nState - 2) & ~3) != 0 || nState == 3)
    {
        unsigned int nValue = pOwner->pConfig->aBucketValue[nBucket];
        int nResult = sub_0000000140AF8CB0((Tables_140AF8CB0*)pOwner->aFilter, nBucket, nValue, &pOwner->aBuckets[nBucket]);
        if (nResult != 0)
            return nResult;
    }
    return (&pOwner->aBuckets[nBucket])->sub_0000000140AF3BA0((void*)pKey, pContext);
}
