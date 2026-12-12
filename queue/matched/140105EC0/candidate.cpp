struct Obj140105EC0
{
    bool b0;
    bool b1;
    char pad2[0xA];
    short nC;
    short nE;
};

// 0x0000000140105EC0
Obj140105EC0* sub_0000000140105EC0(Obj140105EC0* pThis)
{
    pThis->b0 = false;
    pThis->b1 = false;
    pThis->nC = 0x13;
    pThis->nE = 0x13;
    return pThis;
}
