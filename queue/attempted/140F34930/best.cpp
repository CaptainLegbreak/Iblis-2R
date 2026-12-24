void sub_0000000140F32A20();   // 0x0000000140F32A20
struct Filter140F34930;
struct Input140F34930;
void sub_0000000140F346D0(Filter140F34930* pFilter, Input140F34930* pInput);   // 0x0000000140F346D0
void sub_0000000140E91FA0(double* pSamples, void* pOutput);   // 0x0000000140E91FA0
struct Filter140F34930
{
    void* pVTable;
    double* pSamples;
    void* pOutput;
};

// Rebuilds the filter, negates its 128 samples and mirrors them into the second half, then pushes them out.
// 0x0000000140F34930
void sub_0000000140F34930(Filter140F34930* pFilter, Input140F34930* pInput)
{
    sub_0000000140F32A20();
    sub_0000000140F346D0(pFilter, pInput);
    double* pSamples = pFilter->pSamples;
    for (int i = 0; i < 64; ++i)
    {
        double* pPair = &pSamples[i * 2];
        pPair[0] = -pPair[0];
        pPair[1] = -pPair[1];
        pPair[128] = pPair[0];
        pPair[129] = pPair[1];
    }
    sub_0000000140E91FA0(pFilter->pSamples, pFilter->pOutput);
}
