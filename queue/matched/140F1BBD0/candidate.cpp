struct Obj_140F1BBD0 { char pad[0xF4]; int nState; };

// 0x0000000140F1BBD0
int sub_0000000140F1BBD0(Obj_140F1BBD0* pThis)
{
    return pThis->nState == 5 ? 0 : 2;
}
