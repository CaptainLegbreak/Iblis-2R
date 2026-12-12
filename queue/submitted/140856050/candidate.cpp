struct Obj_140856050 { char pad[0x20]; int nType; };

// 0x0000000140856050
int sub_0000000140856050(Obj_140856050* pThis)
{
    return pThis->nType != 1 ? 2 : 0x1800000;
}
