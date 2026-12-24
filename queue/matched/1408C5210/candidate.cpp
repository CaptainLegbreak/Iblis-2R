struct Arg_1408C5210 { char pad[0x50]; int nCount; };
struct Obj_1408C5210 { char pad[0x341]; unsigned char bDirty; };
void sub_00000001408C7630(Obj_1408C5210* pThis, Arg_1408C5210* pArg);   // 0x00000001408C7630

// 0x00000001408C5210
void sub_00000001408C5210(Obj_1408C5210* pThis, Arg_1408C5210* pArg)
{
    pThis->bDirty |= (pArg->nCount == 0);
    sub_00000001408C7630(pThis, pArg);
}
