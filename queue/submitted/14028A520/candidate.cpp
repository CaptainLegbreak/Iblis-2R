struct D2Object14028A520Strc
{
    int nType;                          // 0x00
    int nValue;                         // 0x04
    int n8;                             // 0x08
    int nC;                             // 0x0C
};

// 0x000000014028A520
D2Object14028A520Strc* sub_000000014028A520(D2Object14028A520Strc* pObject)
{
    pObject->nType = 4;
    pObject->n8 = 0;
    pObject->nC = 0;
    pObject->nValue = 0xFF;
    return pObject;
}
