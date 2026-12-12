struct Obj_1408C61B0 { void* vtbl; char* pOwner; };
void sub_0000000140980790(void* pTarget, void* pArg, bool bFlag);   // 0x0000000140980790

// 0x00000001408C61B0
void sub_00000001408C61B0(Obj_1408C61B0* pThis, void* pArg)
{
    sub_0000000140980790(pThis->pOwner + 0xFE70, pArg, true);
}
