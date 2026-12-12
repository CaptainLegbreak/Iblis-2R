struct D2Object140855100Strc
{
    unsigned int nLow;                  // 0x00
    unsigned int nHigh;                 // 0x04
    int n8;                             // 0x08
};

// 0x0000000140855100
D2Object140855100Strc* sub_0000000140855100(D2Object140855100Strc* pObject, unsigned long long nValue)
{
    pObject->nLow = (unsigned int)nValue;
    pObject->nHigh = (unsigned int)(nValue >> 32);
    pObject->n8 = 1;
    return pObject;
}
