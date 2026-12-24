struct Obj_1400BDC50 { int nSize; int nA; int nB; };

// 0x00000001400BDC50
Obj_1400BDC50* sub_00000001400BDC50(Obj_1400BDC50* pThis)
{
    pThis->nSize = 0x1000;
    pThis->nA = -1;
    pThis->nB = -1;
    return pThis;
}
