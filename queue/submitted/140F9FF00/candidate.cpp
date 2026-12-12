struct Obj_140F9FF00 { char pad[0xF4]; int nState; };

// 0x0000000140F9FF00
int sub_0000000140F9FF00(Obj_140F9FF00* pThis)
{
    return pThis->nState == 5 ? 0 : 2;
}
