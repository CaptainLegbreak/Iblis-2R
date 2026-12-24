struct Model_140DB08B0
{
    unsigned char pad000[0x40A];            // 0x000
    unsigned short aAverage[300];           // 0x40A
    unsigned short aFrequency[300];         // 0x662
    unsigned char pad8BA[2];                // 0x8BA
    int nPeriod;                            // 0x8BC
};

struct Model_140DAFA80;
void sub_0000000140DAFA80(Model_140DAFA80* pModel);   // 0x0000000140DAFA80

// 0x0000000140DB08B0
void sub_0000000140DB08B0(Model_140DB08B0* pModel, unsigned long long nSymbol)
{
    pModel->nPeriod = 0x400;
    pModel->aFrequency[nSymbol] += 0x2D5;
    int nSum = 0;

    {
        int i = 0;
        for (;
        i < 300; ++i) {
            int nFrequency = pModel->aFrequency[i];

            nSum += nFrequency;
            pModel->aAverage[i] += (nSum - pModel->aAverage[i]) >> 1;
            pModel->aFrequency[i] = 1;
        }
    }
    sub_0000000140DAFA80((Model_140DAFA80*)pModel);
}
