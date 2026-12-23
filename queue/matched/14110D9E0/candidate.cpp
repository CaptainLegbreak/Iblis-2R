extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_00000001417D9FB0[];   // 0x00000001417D9FB0
extern void* g_00000001417BEC28[];   // 0x00000001417BEC28
struct Message_00000001411E5310 { 
    void MergeFrom(const Message_00000001411E5310& from);   // 0x00000001411E5310
void* pVtbl; void* a[4]; };
struct sub_000000014110D9E0_Value { void* pVtbl; void* pOwner; Message_00000001411E5310 member; };

// 0x000000014110D9E0
sub_000000014110D9E0_Value* sub_000000014110D9E0(sub_000000014110D9E0_Value* pThis, sub_000000014110D9E0_Value* pOut)
{
    pOut->pVtbl = g_0000000141717548;
    pOut->pOwner = pThis->pOwner;
    Message_00000001411E5310* pMember = &pOut->member;
    pMember->pVtbl = g_00000001417D9FB0;
    pMember->a[0] = 0;
    pMember->a[1] = 0;
    pMember->a[2] = 0;
    pMember->a[3] = 0;
    pMember->MergeFrom(*(const Message_00000001411E5310*)(&pThis->member));
    pOut->pVtbl = g_00000001417BEC28;
    return pOut;
}
