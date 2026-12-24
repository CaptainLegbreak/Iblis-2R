struct Output_140E86700
{
    float* pData;                   // 0x00
    int nStride;                    // 0x08
    int nCount;                     // 0x0C
};

struct Indices_140E86700
{
    const unsigned int* pData;      // 0x00
};

struct Values_140E86700
{
    const float* pData;             // 0x00
};

// Gathers the value at each index into the output.
// 0x0000000140E86700
void sub_0000000140E86700(Output_140E86700* pThis, const Indices_140E86700* pIndices, const Values_140E86700* pValues)
{
    float* pOut = pThis->pData;
    unsigned int nSize = pThis->nCount ? pThis->nCount * pThis->nStride : 4;
    float* pEnd = (float*)((char*)pOut + nSize);
    const unsigned int* pIndex = pIndices->pData;
    for (; pOut < pEnd; ++pOut)
        *pOut = pValues->pData[*pIndex++];
}
