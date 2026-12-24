extern char g_0000000141DCF25F;   // 0x0000000141DCF25F
struct View_140643740;
void sub_000000014060FE50(View_140643740* pView, int nId, bool bForce, bool bNotify);   // 0x000000014060FE50
struct Owner_67FF80;
void sub_00000001406105E0(Owner_67FF80* owner);   // 0x00000001406105E0
struct Panel_140C56280 { char aUnk000[0x101]; bool bActive; char aUnk102[0x148-0x102]; int nId; };
struct Object_140C56340 { char aUnk000[0x55C]; int nId; char aUnk560[0x598-0x560]; Panel_140C56280* pPanel; };
void sub_0000000140C56340(Object_140C56340* pObject);   // 0x0000000140C56340
// 0x0000000140C56280
void sub_0000000140C56280(Object_140C56340* pOwner)
{
    if (g_0000000141DCF25F)
        sub_0000000140C56340(pOwner);
    if (!pOwner->pPanel)
        return;
    if (g_0000000141DCF25F && pOwner->pPanel->bActive && pOwner->pPanel->nId != pOwner->nId)
        sub_000000014060FE50((View_140643740*)pOwner->pPanel, pOwner->nId, true, true);
    if (pOwner->pPanel->nId == pOwner->nId)
        sub_00000001406105E0((Owner_67FF80*)pOwner->pPanel);
}
