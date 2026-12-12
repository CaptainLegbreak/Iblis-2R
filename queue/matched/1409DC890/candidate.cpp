struct Obj_1409DC890 { char pad[0x3A8]; char* pOwner; };
void sub_00000001409DF170(void* pTarget);   // 0x00000001409DF170

// 0x00000001409DC890
void sub_00000001409DC890(Obj_1409DC890* pThis)
{
    sub_00000001409DF170(pThis->pOwner + 0x4F0);
}
