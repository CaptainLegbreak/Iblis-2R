struct sub_0000000140797310_Random
{
    void* p00;
    unsigned int* pState;
    unsigned int nIndex;
};

void sub_00000001407977C0(unsigned int* pState);   // 0x00000001407977C0

// 0x0000000140797310
int sub_0000000140797310(sub_0000000140797310_Random* pRandom, int nMin, int nMax)
{
    unsigned int nIndex = pRandom->nIndex;
    unsigned int* pValue;
    unsigned int nNext;
    if (nIndex < 0x270)
    {
        nNext = nIndex + 1;
        pValue = &pRandom->pState[nIndex];
    }
    else
    {
        sub_00000001407977C0(pRandom->pState);
        pValue = pRandom->pState;
        nNext = 1;
    }
    unsigned int nValue = *pValue;
    pRandom->nIndex = nNext;
    return nMin + nValue % (unsigned int)(nMax - nMin + 1);
}
