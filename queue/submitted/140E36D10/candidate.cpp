struct Desc_140E36D10 { unsigned int nSize; unsigned int a, b, c; };
struct Obj_140E36D10 { char pad[0xE4]; Desc_140E36D10 desc; };

// 0x0000000140E36D10
int sub_0000000140E36D10(Obj_140E36D10* pThis, Desc_140E36D10* pOut)
{
    *pOut = pThis->desc;
    pOut->nSize = 0x10;
    return 0;
}
