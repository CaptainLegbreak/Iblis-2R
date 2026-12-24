struct Link_1406F4280
{
    int nNext;                      // 0x00
    char unk0x04[8];
};

struct Record_1406F4280
{
    char unk0x00[0xC];
    int nNextFree;                  // 0x0C
    char unk0x10[0x0C];
    Link_1406F4280 aLinks[2];       // 0x1C, 12 bytes each
    char unk0x34[0x58 - 0x34];
};

struct Pool_1406F4280
{
    char unk0x000[0x6B8];
    Record_1406F4280* pRecords;     // 0x6B8
    int nUsed;                      // 0x6C0
    char unk0x6C4[8];
    int nFreeHead;                  // 0x6CC
};

void sub_0000000140715090(Record_1406F4280* pRecord, Pool_1406F4280* pPool);   // 0x0000000140715090

struct Chain_1406F4280
{
    char unk0x00[0x30];
    int nHead;                      // 0x30
};

// Walks the chain from nHead (each link names a record and one of its two link slots), releasing every record back
// to the pool's free list.
// 0x00000001406F4280
void sub_00000001406F4280(Chain_1406F4280* pChain, Pool_1406F4280* pPool)
{
    int nLink = pChain->nHead;
    while (nLink != -1)
    {
        int nRecord = nLink >> 1;
        nLink = pPool->pRecords[nRecord].aLinks[nLink & 1].nNext;
        if (nRecord != -1)
        {
            sub_0000000140715090(&pPool->pRecords[nRecord], pPool);
            pPool->pRecords[nRecord].nNextFree = pPool->nFreeHead;
            --pPool->nUsed;
            pPool->nFreeHead = nRecord;
        }
    }
}
