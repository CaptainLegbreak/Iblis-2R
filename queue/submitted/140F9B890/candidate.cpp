struct Obj_140F9B890 { char pad[0x150]; int nState; };

// 0x0000000140F9B890
int sub_0000000140F9B890(Obj_140F9B890* pThis)
{
    return pThis->nState == 1 ? 0 : 2;
}
