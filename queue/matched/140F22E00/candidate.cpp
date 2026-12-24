struct Obj_140F22E00 { char pad[0x1B8]; int nState; };

// 0x0000000140F22E00
int sub_0000000140F22E00(Obj_140F22E00* pThis)
{
    return pThis->nState == 6 ? 0 : 2;
}
