void sub_0000000140805540(void* pData, int nId, int nSize);   // 0x0000000140805540

struct Column_1410033F0
{
    char unk0x00[0x48];
    signed char* pSigns;                        // 0x48
};

struct Range_1410033F0
{
    const unsigned int* pIndices;               // 0x00
    void* pEnd;                                 // 0x08
};

struct Node_1410033F0
{
    char unk0x00[0x10];
    Column_1410033F0* pColumn;                  // 0x10
    Range_1410033F0 tRange;                     // 0x18
    int nIndex;                                 // 0x28
};

struct Source_1410033F0
{
    void* p00;                                  // 0x00
    Node_1410033F0* pNode;                      // 0x08
};

struct Output_1410033F0
{
    int* pData;                                 // 0x00
    int nCount;                                 // 0x08
    int nRows;                                  // 0x0C
};

// Writes the sign mask (0 or -1) of the column's entries into the output: one entry repeated when the node has a single
// index, otherwise one per index in its range.
// 0x00000001410033F0
void sub_00000001410033F0(Output_1410033F0* pOut, Source_1410033F0* pSource)
{
    Node_1410033F0* pNode = pSource->pNode;
    signed char* pSigns = pNode->pColumn->pSigns;
    int nIndex = pNode->nIndex;
    if (nIndex >= 0)
    {
        sub_0000000140805540(pOut->pData, pSigns[(unsigned int)nIndex] < 0 ? -1 : 0, pOut->nCount);
        return;
    }
    Range_1410033F0 tRange = pNode->tRange;
    int* pData = pOut->pData;
    unsigned int nBytes = pOut->nRows ? pOut->nRows * pOut->nCount : 4;
    int* pEnd = (int*)((char*)pData + nBytes);
    const unsigned int* pIndices = tRange.pIndices;
    for (; pData < pEnd; ++pData)
        *pData = pSigns[*pIndices++] >> 7;
}
