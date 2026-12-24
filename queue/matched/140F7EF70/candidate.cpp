struct Inner_140F7EF70 { char pad[0x28]; int nIndex; };
struct Arg_140F7EF70 { void* p0; Inner_140F7EF70* pInner; };
void sub_0000000140F7ED60(void* pThis, Arg_140F7EF70* pArg);   // 0x0000000140F7ED60
void sub_0000000140F7EBB0(void* pThis, Arg_140F7EF70* pArg);   // 0x0000000140F7EBB0

// 0x0000000140F7EF70
void sub_0000000140F7EF70(void* pThis, Arg_140F7EF70* pArg)
{
    if (pArg->pInner->nIndex >= 0)
        sub_0000000140F7ED60(pThis, pArg);
    else
        sub_0000000140F7EBB0(pThis, pArg);
}
