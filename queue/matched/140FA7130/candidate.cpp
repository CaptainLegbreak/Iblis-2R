struct Obj_140FA7130 { char pad[0x1B8]; int nState; };

// 0x0000000140FA7130
int sub_0000000140FA7130(Obj_140FA7130* pThis)
{
    return pThis->nState == 6 ? 0 : 2;
}
