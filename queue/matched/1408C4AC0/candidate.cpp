struct Obj_1408C4AC0 { char pad[0x344]; int nMode; };
void sub_00000001408CEEF0(Obj_1408C4AC0* pThis);   // 0x00000001408CEEF0
void sub_00000001408CF0F0(Obj_1408C4AC0* pThis);   // 0x00000001408CF0F0

// 0x00000001408C4AC0
void sub_00000001408C4AC0(Obj_1408C4AC0* pThis)
{
    if (!pThis->nMode)
        sub_00000001408CEEF0(pThis);
    else
        sub_00000001408CF0F0(pThis);
}
