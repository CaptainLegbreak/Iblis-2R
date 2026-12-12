struct Obj_140937660 { char pad[0x4E4]; int nMode; };
void sub_00000001409411E0(Obj_140937660* pThis);   // 0x00000001409411E0
void sub_00000001409413E0(Obj_140937660* pThis);   // 0x00000001409413E0

// 0x0000000140937660
void sub_0000000140937660(Obj_140937660* pThis)
{
    if (!pThis->nMode)
        sub_00000001409411E0(pThis);
    else
        sub_00000001409413E0(pThis);
}
