// iblis: fp:fast
// 0x0000000140ECBFA0
unsigned int sub_0000000140ECBFA0(const float* pValues)
{
    float fMax = pValues[0];
    unsigned int nBest = 0;
    for (unsigned int i = 1; i < 3; ++i)
    {
        if (pValues[i] > fMax)
        {
            fMax = pValues[i];
            nBest = i;
        }
    }
    return nBest;
}
