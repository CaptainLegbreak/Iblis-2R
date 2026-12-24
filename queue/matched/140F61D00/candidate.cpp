struct Desc_140F61D00
{
    int* pValue;                            // 0x00
    char aUnk08[0x0C - 0x08];
    int nMode;                              // 0x0C
};

int sub_0000000140F68230(void* pB, void* pC, int nValue, void* pA, int nKind, int nSizeA, int nSizeB);   // 0x0000000140F68230
int sub_0000000140F68550(void* pB, void* pC, Desc_140F61D00* pDesc, void* pA, int nKind, int nSizeA, int nSizeB);   // 0x0000000140F68550
// iblis: differs legacy source spelling; ABI-identical to the verified prototype

// 0x0000000140F61D00
int sub_0000000140F61D00(void* pA, void* pB, void* pC, Desc_140F61D00* pDesc)
{
    if (pDesc->nMode == 0)
    {
        return sub_0000000140F68230(pB, pC, *pDesc->pValue, pA, 2, 4, 4);
    }
    return sub_0000000140F68550(pB, pC, pDesc, pA, 2, 4, 4);
}
