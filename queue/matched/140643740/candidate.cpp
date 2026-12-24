extern char g_0000000141DCF25F;   // 0x0000000141DCF25F
struct View_140643740
{
    char unk0x000[0x101];
    bool bActive;   // 0x101
    char unk0x102[0x46];
    int nId;   // 0x148
};
void sub_000000014060FE50(View_140643740* pView, int nId, bool bForce, bool bNotify);   // 0x000000014060FE50
struct Owner_67FF80;
void sub_00000001406105E0(Owner_67FF80* owner);   // 0x00000001406105E0
struct Owner_140643740
{
    char unk0x000[0x55C];
    int nId;   // 0x55C
    char unk0x560[0x38];
    View_140643740* pView;   // 0x598
};
// 0x0000000140643740
void sub_0000000140643740(Owner_140643740* pOwner)
{
    View_140643740* pView = pOwner->pView;
    if (!pView)
        return;
    if (g_0000000141DCF25F && pView->bActive && pView->nId != pOwner->nId)
    {
        bool bTrue = true;
        sub_000000014060FE50(pView, pOwner->nId, bTrue, bTrue);
    }
    if (pOwner->pView->nId == pOwner->nId)
        sub_00000001406105E0((Owner_67FF80*)pOwner->pView);
}
