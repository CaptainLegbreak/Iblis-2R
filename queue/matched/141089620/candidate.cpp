extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_00000001416ECDE8[];   // 0x00000001416ECDE8
extern void* g_00000001416D11A0[];   // 0x00000001416D11A0
struct Message_0000000141160AD0 { 
    void MergeFrom(const Message_0000000141160AD0& from);   // 0x0000000141160AD0
void* pVtbl; void* a[4]; };
struct sub_0000000141089620_Value { void* pVtbl; void* pOwner; Message_0000000141160AD0 member; };

// 0x0000000141089620
sub_0000000141089620_Value* sub_0000000141089620(sub_0000000141089620_Value* pThis, sub_0000000141089620_Value* pOut)
{
    pOut->pVtbl = g_000000014162B7F8;
    pOut->pOwner = pThis->pOwner;
    Message_0000000141160AD0* pMember = &pOut->member;
    pMember->pVtbl = g_00000001416ECDE8;
    pMember->a[0] = 0;
    pMember->a[1] = 0;
    pMember->a[2] = 0;
    pMember->a[3] = 0;
    pMember->MergeFrom(*(const Message_0000000141160AD0*)(&pThis->member));
    pOut->pVtbl = g_00000001416D11A0;
    return pOut;
}
