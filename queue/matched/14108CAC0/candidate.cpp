// Blends two streams of floats: for each index, reads both, and writes the value between them.
struct Stream_14108CAC0
{
    const char* pData;                      // 0x00
    char unk0x08[4];
    unsigned int nStride;                   // 0x0C
};

// 0x000000014108CAC0
bool sub_000000014108CAC0(float* pOut, const Stream_14108CAC0* pFrom, const Stream_14108CAC0* pTo, const unsigned int* pIndices, const float* pBlend, unsigned int nCount)
{
    for (unsigned int i = 0; i < nCount; ++i)
    {
        const unsigned int nIndex = pIndices[i];
        const float fFrom = *(const float*)(pFrom->pData + nIndex * pFrom->nStride);
        const float fTo = *(const float*)(pTo->pData + nIndex * pTo->nStride);
        pOut[i] = (fTo - fFrom) * pBlend[i] + fFrom;
    }
    return true;
}
