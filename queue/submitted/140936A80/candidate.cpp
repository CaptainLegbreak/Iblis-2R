struct Arg_140936A80 { char pad[0x50]; int nCount; };
struct Obj_140936A80 { char pad[0x341]; unsigned char bDirty; };
void sub_0000000140938EA0(Obj_140936A80* pThis, Arg_140936A80* pArg);   // 0x0000000140938EA0

// 0x0000000140936A80
void sub_0000000140936A80(Obj_140936A80* pThis, Arg_140936A80* pArg)
{
    pThis->bDirty |= (pArg->nCount == 0);
    sub_0000000140938EA0(pThis, pArg);
}
