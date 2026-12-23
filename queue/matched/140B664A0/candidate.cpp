// Picks one of 16 buckets from a 9-byte key (its bytes xored, folded, plus a salt); in some states it first offers
// the key to 0x140B72C20, then hands it to the bucket.
struct Worker_140B6DA80
{
    int sub_0000000140B6DB10(void* pArg1, void* pArg2);   // 0x0000000140B6DB10
    unsigned char aData[0x78];
};
struct Config_140B664A0
{
    unsigned char pad00[0x110];
    unsigned int aBucketValue[16];          // 0x110
};
struct Owner_140B664A0
{
    unsigned char pad00[0x38];
    int nState;                             // 0x38
    unsigned char pad3C[0x60 - 0x3C];
    Config_140B664A0* pConfig;              // 0x60
    unsigned char pad68[0xB0 - 0x68];
    unsigned char aFilter[0x1C8 - 0xB0];    // 0xB0
    Worker_140B6DA80 aBuckets[16];          // 0x1C8
};
struct Tables_140B72C20;
int sub_0000000140B72C20(Tables_140B72C20* pThis, unsigned int nTable, unsigned int nVersion, Worker_140B6DA80* pBucket);   // 0x0000000140B72C20

// 0x0000000140B664A0
int sub_0000000140B664A0(Owner_140B664A0* pOwner, const unsigned char* pKey, unsigned char nSalt, void* pContext)
{
    unsigned int nHash = pKey[8] ^ pKey[7] ^ pKey[6] ^ pKey[5] ^ pKey[4] ^ pKey[3] ^ pKey[2] ^ pKey[1] ^ pKey[0];
    unsigned int nBucket = (((nHash >> 4) ^ nHash) + nSalt) & 0xF;
    int nState = pOwner->nState;
    if (((nState - 2) & ~3) != 0 || nState == 3)
    {
        unsigned int nValue = pOwner->pConfig->aBucketValue[nBucket];
        int nResult = sub_0000000140B72C20((Tables_140B72C20*)pOwner->aFilter, nBucket, nValue, &pOwner->aBuckets[nBucket]);
        if (nResult != 0)
            return nResult;
    }
    return (&pOwner->aBuckets[nBucket])->sub_0000000140B6DB10((void*)pKey, pContext);
}
