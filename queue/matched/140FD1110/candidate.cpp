struct Generator_0000000140FD1110
{
    void* pContext;                        // 0x00
    float (*pfnNext)(void* pContext);      // 0x08
};

struct FloatArray_0000000140FD1110
{
    float* pData;            // 0x00
    unsigned int nCount;     // 0x08
};

// Fills every element of the array with the next value from the generator and returns their sum.
// 0x0000000140FD1110
float sub_0000000140FD1110(Generator_0000000140FD1110* pGenerator, int nUnused, FloatArray_0000000140FD1110* pArray)
{
    float fSum = 0.0f;
    unsigned int nCount = pArray->nCount;
    if (nCount > 0)
    {
        for (unsigned int i = 0; i < nCount; ++i)
        {
            float (*pfnNext)(void*) = pGenerator->pfnNext;
            float f = pfnNext(pGenerator->pContext);
            fSum += f;
            pArray->pData[i] = f;
        }
    }
    return fSum;
}
