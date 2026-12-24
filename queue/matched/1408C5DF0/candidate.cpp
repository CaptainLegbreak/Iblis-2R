struct Obj_1408C5DF0 { char pad[0x4E4]; int nMode; };
void sub_00000001408CF970(Obj_1408C5DF0* pThis);   // 0x00000001408CF970
void sub_00000001408CFB70(Obj_1408C5DF0* pThis);   // 0x00000001408CFB70

// 0x00000001408C5DF0
void sub_00000001408C5DF0(Obj_1408C5DF0* pThis)
{
    if (!pThis->nMode)
        sub_00000001408CF970(pThis);
    else
        sub_00000001408CFB70(pThis);
}
