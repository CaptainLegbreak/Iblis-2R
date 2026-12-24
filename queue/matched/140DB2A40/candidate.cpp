struct Desc_140DB2A40 { unsigned int nSize; unsigned int a, b, c; };
struct Obj_140DB2A40 { char pad[0xE4]; Desc_140DB2A40 desc; };

// 0x0000000140DB2A40
int sub_0000000140DB2A40(Obj_140DB2A40* pThis, Desc_140DB2A40* pOut)
{
    *pOut = pThis->desc;
    pOut->nSize = 0x10;
    return 0;
}
