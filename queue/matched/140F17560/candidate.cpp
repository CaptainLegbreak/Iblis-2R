struct Obj_140F17560 { char pad[0x150]; int nState; };

// 0x0000000140F17560
int sub_0000000140F17560(Obj_140F17560* pThis)
{
    return pThis->nState == 1 ? 0 : 2;
}
