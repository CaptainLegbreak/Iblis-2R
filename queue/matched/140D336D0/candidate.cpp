// Copies the record: two pointers, two flags, the optional value, the nested block, a flag and the last pointer.
struct Block_140D336D0;
void Record_1406AEBB0(Block_140D336D0* pDst, const Block_140D336D0* pSrc);   // 0x00000001406AEBB0
// iblis: differs legacy source spelling; ABI-identical to the verified prototype

struct Record_140D336D0
{
    void* p00;                              // 0x00
    void* p08;                              // 0x08
    bool b10;                               // 0x10
    bool b11;                               // 0x11
    char pad12[0x2];
    int nValue;                             // 0x14
    bool bHasValue;                         // 0x18
    char pad19[0x7];
    char aBlock[0x98 - 0x20];               // 0x20
    bool b98;                               // 0x98
    char pad99[0xA8 - 0x99];
    void* pA8;                              // 0xA8
};

// 0x0000000140D336D0
Record_140D336D0* sub_0000000140D336D0(Record_140D336D0* pDst, const Record_140D336D0* pSrc)
{
    pDst->p00 = pSrc->p00;
    pDst->p08 = pSrc->p08;
    pDst->b10 = pSrc->b10;
    pDst->b11 = pSrc->b11;
    pDst->bHasValue = pSrc->bHasValue;
    if (pDst->bHasValue)
        pDst->nValue = pSrc->nValue;
    ::Record_1406AEBB0(reinterpret_cast<Block_140D336D0*>(pDst->aBlock), reinterpret_cast<const Block_140D336D0*>(pSrc->aBlock));
    pDst->b98 = pSrc->b98;
    pDst->pA8 = pSrc->pA8;
    return pDst;
}
