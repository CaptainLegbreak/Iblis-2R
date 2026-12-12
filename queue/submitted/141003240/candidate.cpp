struct Inner_141003240 { char pad[0x28]; int nIndex; };
struct Arg_141003240 { void* p0; Inner_141003240* pInner; };
void sub_0000000141003030(void* pThis, Arg_141003240* pArg);   // 0x0000000141003030
void sub_0000000141002E80(void* pThis, Arg_141003240* pArg);   // 0x0000000141002E80

// 0x0000000141003240
void sub_0000000141003240(void* pThis, Arg_141003240* pArg)
{
    if (pArg->pInner->nIndex >= 0)
        sub_0000000141003030(pThis, pArg);
    else
        sub_0000000141002E80(pThis, pArg);
}
