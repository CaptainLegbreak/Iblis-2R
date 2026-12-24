struct Arg_1408C5B90 { char pad[0x50]; int nCount; };
struct Obj_1408C5B90 { char pad[0x601]; unsigned char bDirty; };
void sub_00000001408C7C10(Obj_1408C5B90* pThis, Arg_1408C5B90* pArg);   // 0x00000001408C7C10

// 0x00000001408C5B90
void sub_00000001408C5B90(Obj_1408C5B90* pThis, Arg_1408C5B90* pArg)
{
    pThis->bDirty |= (pArg->nCount == 0);
    sub_00000001408C7C10(pThis, pArg);
}
