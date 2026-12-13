void sub_0000000140FB6D50();   // 0x0000000140FB6D50
struct Filter140FB8C00;
struct Input140FB8C00;
void sub_0000000140FB89A0(Filter140FB8C00* pFilter, Input140FB8C00* pInput);   // 0x0000000140FB89A0
void sub_0000000140F162D0(double* pSamples, void* pOutput);   // 0x0000000140F162D0
struct Filter140FB8C00
{
    void* pVTable;
    double* pSamples;
    void* pOutput;
};

// Rebuilds the filter, negates its 128 samples and mirrors them into the second half, then pushes them out.
// 0x0000000140FB8C00
void sub_0000000140FB8C00(Filter140FB8C00* pFilter, Input140FB8C00* pInput)
{
    sub_0000000140FB6D50();
    sub_0000000140FB89A0(pFilter, pInput);
    double* pSamples = pFilter->pSamples;
    for (int i = 0; i < 64; ++i)
    {
        double* pPair = &pSamples[i * 2];
        pPair[0] = -pPair[0];
        pPair[1] = -pPair[1];
        pPair[128] = pPair[0];
        pPair[129] = pPair[1];
    }
    sub_0000000140F162D0(pFilter->pSamples, pFilter->pOutput);
}
