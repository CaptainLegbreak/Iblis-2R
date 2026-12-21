struct Desc_140FE5FD0
{
    int* pValue;                            // 0x00
    char aUnk08[0x0C - 0x08];
    int nMode;                              // 0x0C
};

int sub_0000000140FEC500(void* pB, void* pC, int nValue, void* pA, int nKind, int nSizeA, int nSizeB);   // 0x0000000140FEC500
int sub_0000000140FEC820(void* pB, void* pC, Desc_140FE5FD0* pDesc, void* pA, int nKind, int nSizeA, int nSizeB);   // 0x0000000140FEC820
// iblis: differs legacy source spelling; ABI-identical to the verified prototype

// 0x0000000140FE5FD0
int sub_0000000140FE5FD0(void* pA, void* pB, void* pC, Desc_140FE5FD0* pDesc)
{
    if (pDesc->nMode == 0)
    {
        return sub_0000000140FEC500(pB, pC, *pDesc->pValue, pA, 2, 4, 4);
    }
    return sub_0000000140FEC820(pB, pC, pDesc, pA, 2, 4, 4);
}
