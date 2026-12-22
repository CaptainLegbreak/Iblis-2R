extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_00000001417D9FB0[];   // 0x00000001417D9FB0
extern void* g_00000001417BEC28[];   // 0x00000001417BEC28
struct sub_000000014110D9E0_Member { void* pVtbl; void* a[4]; };
struct sub_000000014110D9E0_Value { void* pVtbl; void* pOwner; sub_000000014110D9E0_Member member; };
void sub_00000001411E5310(sub_000000014110D9E0_Member* pDst, sub_000000014110D9E0_Member* pSrc);   // 0x00000001411E5310

// 0x000000014110D9E0
sub_000000014110D9E0_Value* sub_000000014110D9E0(sub_000000014110D9E0_Value* pThis, sub_000000014110D9E0_Value* pOut)
{
    pOut->pVtbl = g_0000000141717548;
    pOut->pOwner = pThis->pOwner;
    sub_000000014110D9E0_Member* pMember = &pOut->member;
    pMember->pVtbl = g_00000001417D9FB0;
    pMember->a[0] = 0;
    pMember->a[1] = 0;
    pMember->a[2] = 0;
    pMember->a[3] = 0;
    sub_00000001411E5310(pMember, &pThis->member);
    pOut->pVtbl = g_00000001417BEC28;
    return pOut;
}
