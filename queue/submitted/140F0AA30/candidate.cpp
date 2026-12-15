struct Output_140F0AA30
{
    float* pData;                   // 0x00
    int nStride;                    // 0x08
    int nCount;                     // 0x0C
};

struct Indices_140F0AA30
{
    const unsigned int* pData;      // 0x00
};

struct Values_140F0AA30
{
    const float* pData;             // 0x00
};

// Gathers the value at each index into the output.
// 0x0000000140F0AA30
void sub_0000000140F0AA30(Output_140F0AA30* pThis, const Indices_140F0AA30* pIndices, const Values_140F0AA30* pValues)
{
    float* pOut = pThis->pData;
    unsigned int nSize = pThis->nCount ? pThis->nCount * pThis->nStride : 4;
    float* pEnd = (float*)((char*)pOut + nSize);
    const unsigned int* pIndex = pIndices->pData;
    for (; pOut < pEnd; ++pOut)
        *pOut = pValues->pData[*pIndex++];
}
