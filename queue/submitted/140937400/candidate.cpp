struct Arg_140937400 { char pad[0x50]; int nCount; };
struct Obj_140937400 { char pad[0x601]; unsigned char bDirty; };
void sub_0000000140939480(Obj_140937400* pThis, Arg_140937400* pArg);   // 0x0000000140939480

// 0x0000000140937400
void sub_0000000140937400(Obj_140937400* pThis, Arg_140937400* pArg)
{
    pThis->bDirty |= (pArg->nCount == 0);
    sub_0000000140939480(pThis, pArg);
}
