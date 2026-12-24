struct Obj_140F2A7A0 { char pad[0x14C]; int nState; };

// 0x0000000140F2A7A0
int sub_0000000140F2A7A0(Obj_140F2A7A0* pThis)
{
    return pThis->nState == 1 ? 0 : 2;
}
