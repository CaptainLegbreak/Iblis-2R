struct Generator_00000001410553E0
{
    void* pContext;                        // 0x00
    float (*pfnNext)(void* pContext);      // 0x08
};

struct FloatArray_00000001410553E0
{
    float* pData;            // 0x00
    unsigned int nCount;     // 0x08
};

// Fills every element of the array with the next value from the generator and returns their sum.
// 0x00000001410553E0
float sub_00000001410553E0(Generator_00000001410553E0* pGenerator, int nUnused, FloatArray_00000001410553E0* pArray)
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
