struct Obj_140969C80 { char pad[0x3A8]; char* pOwner; };
void sub_000000014096C560(void* pTarget);   // 0x000000014096C560

// 0x0000000140969C80
void sub_0000000140969C80(Obj_140969C80* pThis)
{
    sub_000000014096C560(pThis->pOwner + 0x4F0);
}
