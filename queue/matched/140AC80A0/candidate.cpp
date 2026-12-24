struct Obj_140AC80A0 { char pad[0x10]; int nId; };
void sub_0000000140AC4DA0(Obj_140AC80A0* pThis, int nId);   // 0x0000000140AC4DA0

// 0x0000000140AC80A0
bool sub_0000000140AC80A0(Obj_140AC80A0* pThis)
{
    sub_0000000140AC4DA0(pThis, pThis->nId);
    return true;
}
