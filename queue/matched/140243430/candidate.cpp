struct D2Object140243430Strc
{
    int nType;                          // 0x00
    int nValue;                         // 0x04
    int n8;                             // 0x08
    int nC;                             // 0x0C
};

// 0x0000000140243430
D2Object140243430Strc* sub_0000000140243430(D2Object140243430Strc* pObject)
{
    pObject->nType = 4;
    pObject->n8 = 0;
    pObject->nC = 0;
    pObject->nValue = 0xFF;
    return pObject;
}
