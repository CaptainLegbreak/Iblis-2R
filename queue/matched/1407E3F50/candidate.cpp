struct D2Object1407E3F50Strc
{
    unsigned int nLow;                  // 0x00
    unsigned int nHigh;                 // 0x04
    int n8;                             // 0x08
};

// 0x00000001407E3F50
D2Object1407E3F50Strc* sub_00000001407E3F50(D2Object1407E3F50Strc* pObject, unsigned long long nValue)
{
    pObject->nLow = (unsigned int)nValue;
    pObject->nHigh = (unsigned int)(nValue >> 32);
    pObject->n8 = 1;
    return pObject;
}
