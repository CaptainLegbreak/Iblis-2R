struct D2Object1404B0BD0Strc
{
    unsigned char b0;                   // 0x00
    unsigned char b1;                   // 0x01
    unsigned char b2;                   // 0x02
    int n4;                             // 0x04
    int n8;                             // 0x08
    int nC;                             // 0x0C
};

// 0x00000001404B0BD0
D2Object1404B0BD0Strc* sub_00000001404B0BD0(D2Object1404B0BD0Strc* pObject)
{
    pObject->b0 = 10;
    pObject->b1 = 9;
    pObject->b2 = 8;
    pObject->n4 = 0;
    pObject->n8 = 0;
    pObject->nC = 0;
    return pObject;
}
