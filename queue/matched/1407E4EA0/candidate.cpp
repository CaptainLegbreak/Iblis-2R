struct Obj_1407E4EA0 { char pad[0x20]; int nType; };

// 0x00000001407E4EA0
int sub_00000001407E4EA0(Obj_1407E4EA0* pThis)
{
    return pThis->nType != 1 ? 2 : 0x1800000;
}
