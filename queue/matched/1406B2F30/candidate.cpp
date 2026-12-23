extern char g_0000000141EBE4B7;   // 0x0000000141EBE4B7
struct View_1406B2F30
{
    char unk0x000[0x101];
    bool bActive;   // 0x101
    char unk0x102[0x46];
    int nId;   // 0x148
};
void sub_000000014067F7A0(View_1406B2F30* pView, int nId, bool bForce, bool bNotify);   // 0x000000014067F7A0
struct Owner_67FF80;
void sub_000000014067FF80(Owner_67FF80* owner);   // 0x000000014067FF80
struct Owner_1406B2F30
{
    char unk0x000[0x55C];
    int nId;   // 0x55C
    char unk0x560[0x38];
    View_1406B2F30* pView;   // 0x598
};
// 0x00000001406B2F30
void sub_00000001406B2F30(Owner_1406B2F30* pOwner)
{
    View_1406B2F30* pView = pOwner->pView;
    if (!pView)
        return;
    if (g_0000000141EBE4B7 && pView->bActive && pView->nId != pOwner->nId)
    {
        bool bTrue = true;
        sub_000000014067F7A0(pView, pOwner->nId, bTrue, bTrue);
    }
    if (pOwner->pView->nId == pOwner->nId)
        sub_000000014067FF80((Owner_67FF80*)pOwner->pView);
}
