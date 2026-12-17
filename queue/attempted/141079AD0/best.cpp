// Advances every seed of a linear congruential generator nSteps times (x = x * 0xD0F95 + 0xD19EC3) and writes each
// step's value to the output, seed-major: pOut[i * nSteps + k] is seed i after k + 1 steps. One to four steps have
// their own loops (MSVC vectorizes them); more go through the strided loop.

struct SeedArray_141079AD0
{
    unsigned int* pSeeds;           // 0x00
    unsigned int nCount;            // 0x08
};

// 0x0000000141079AD0
void sub_0000000141079AD0(unsigned int nSteps, unsigned int** ppOut, SeedArray_141079AD0* pArray)
{
    if (nSteps == 1)
    {
        unsigned int* pOut = *ppOut;
        for (unsigned int* pSeed = pArray->pSeeds; pSeed < pArray->pSeeds + pArray->nCount; ++pSeed)
        {
            *pSeed = *pSeed * 0xD0F95 + 0xD19EC3;
            *pOut++ = *pSeed;
        }
    }
    else if (nSteps == 2)
    {
        unsigned int* pOut = *ppOut;
        for (unsigned int* pSeed = pArray->pSeeds; pSeed < pArray->pSeeds + pArray->nCount; ++pSeed)
        {
            unsigned int nValue0 = *pSeed * 0xD0F95 + 0xD19EC3;
            unsigned int nValue1 = nValue0 * 0xD0F95 + 0xD19EC3;
            pOut[0] = nValue0;
            pOut[1] = nValue1;
            pOut += 2;
            *pSeed = nValue1;
        }
    }
    else if (nSteps == 3)
    {
        unsigned int* pOut = *ppOut;
        for (unsigned int* pSeed = pArray->pSeeds; pSeed < pArray->pSeeds + pArray->nCount; ++pSeed)
        {
            unsigned int nValue0 = *pSeed * 0xD0F95 + 0xD19EC3;
            unsigned int nValue1 = nValue0 * 0xD0F95 + 0xD19EC3;
            unsigned int nValue2 = nValue1 * 0xD0F95 + 0xD19EC3;
            pOut[0] = nValue0;
            pOut[1] = nValue1;
            pOut[2] = nValue2;
            pOut += 3;
            *pSeed = nValue2;
        }
    }
    else if (nSteps == 4)
    {
        unsigned int* pOut = *ppOut;
        for (unsigned int* pSeed = pArray->pSeeds; pSeed < pArray->pSeeds + pArray->nCount; ++pSeed)
        {
            unsigned int nValue0 = *pSeed * 0xD0F95 + 0xD19EC3;
            unsigned int nValue1 = nValue0 * 0xD0F95 + 0xD19EC3;
            unsigned int nValue2 = nValue1 * 0xD0F95 + 0xD19EC3;
            unsigned int nValue3 = nValue2 * 0xD0F95 + 0xD19EC3;
            pOut[0] = nValue0;
            pOut[1] = nValue1;
            pOut[2] = nValue2;
            pOut[3] = nValue3;
            pOut += 4;
            *pSeed = nValue3;
        }
    }
    else
    {
        for (unsigned int nStep = 0; nStep < nSteps; ++nStep)
        {
            unsigned int* pOut = *ppOut + nStep;
            for (unsigned int* pSeed = pArray->pSeeds; pSeed < pArray->pSeeds + pArray->nCount; ++pSeed)
            {
                *pSeed = *pSeed * 0xD0F95 + 0xD19EC3;
                *pOut = *pSeed;
                pOut += nSteps;
            }
        }
    }
}
