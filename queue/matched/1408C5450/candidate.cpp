struct Obj_1408C5450 { char pad[0x604]; int nMode; };
void sub_00000001408CF430(Obj_1408C5450* pThis);   // 0x00000001408CF430
void sub_00000001408CF630(Obj_1408C5450* pThis);   // 0x00000001408CF630

// 0x00000001408C5450
void sub_00000001408C5450(Obj_1408C5450* pThis)
{
    if (!pThis->nMode)
        sub_00000001408CF430(pThis);
    else
        sub_00000001408CF630(pThis);
}
