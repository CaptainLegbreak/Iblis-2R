struct Obj1400E9810
{
    bool b0;
    bool b1;
    char pad2[0xA];
    short nC;
    short nE;
};

// 0x00000001400E9810
Obj1400E9810* sub_00000001400E9810(Obj1400E9810* pThis)
{
    pThis->b0 = false;
    pThis->b1 = false;
    pThis->nC = 0x13;
    pThis->nE = 0x13;
    return pThis;
}
