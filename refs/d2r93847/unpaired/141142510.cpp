struct sub_0000000141142510_Self
{
    char _unk0x00[0x8];
    int nKey;                                        // +0x08
    unsigned int nHashC;                             // +0x0C
    unsigned int nHash10;                            // +0x10
    unsigned int nHash14;                            // +0x14
    void* pSource;                                   // +0x18
};

unsigned int sub_000000014110E6B0(void* pSource, int nKey);   // 0x000000014110E6B0

// 0x0000000141142510
unsigned int sub_0000000141142510(sub_0000000141142510_Self* pSelf)
{
    return pSelf->nHash10 ^ (sub_000000014110E6B0(pSelf->pSource, pSelf->nKey)) ^ pSelf->nHashC ^ pSelf->nHash14;
}
