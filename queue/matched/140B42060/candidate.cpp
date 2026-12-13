struct Obj_140B42060 { char pad[0x10]; int nId; };
void sub_0000000140B3ED60(Obj_140B42060* pThis, int nId);   // 0x0000000140B3ED60

// 0x0000000140B42060
bool sub_0000000140B42060(Obj_140B42060* pThis)
{
    sub_0000000140B3ED60(pThis, pThis->nId);
    return true;
}
