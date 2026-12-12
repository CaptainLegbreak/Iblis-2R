struct Obj_140936CC0 { char pad[0x604]; int nMode; };
void sub_0000000140940CA0(Obj_140936CC0* pThis);   // 0x0000000140940CA0
void sub_0000000140940EA0(Obj_140936CC0* pThis);   // 0x0000000140940EA0

// 0x0000000140936CC0
void sub_0000000140936CC0(Obj_140936CC0* pThis)
{
    if (!pThis->nMode)
        sub_0000000140940CA0(pThis);
    else
        sub_0000000140940EA0(pThis);
}
