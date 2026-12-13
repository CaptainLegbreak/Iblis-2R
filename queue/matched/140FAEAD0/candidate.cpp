struct Obj_140FAEAD0 { char pad[0x14C]; int nState; };

// 0x0000000140FAEAD0
int sub_0000000140FAEAD0(Obj_140FAEAD0* pThis)
{
    return pThis->nState == 1 ? 0 : 2;
}
