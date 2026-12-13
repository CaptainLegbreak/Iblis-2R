struct Model_140E34B80
{
    unsigned char pad000[0x40A];            // 0x000
    unsigned short aAverage[300];           // 0x40A
    unsigned short aFrequency[300];         // 0x662
    unsigned char pad8BA[2];                // 0x8BA
    int nPeriod;                            // 0x8BC
};

void sub_0000000140E33D50(Model_140E34B80* pModel);   // 0x0000000140E33D50

// 0x0000000140E34B80
void sub_0000000140E34B80(Model_140E34B80* pModel, unsigned long long nSymbol)
{
    pModel->nPeriod = 0x400;
    pModel->aFrequency[nSymbol] += 0x2D5;
    int nSum = 0;
    unsigned short* pFrequency = pModel->aFrequency;
    for (int i = 0; i < 300; ++i)
    {
        int nFrequency = pFrequency[i];
        pFrequency[i] = 1;
        nSum += nFrequency;
        pModel->aAverage[i] += (nSum - pModel->aAverage[i]) >> 1;
    }
    sub_0000000140E33D50(pModel);
}
