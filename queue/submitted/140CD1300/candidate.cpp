extern char g_0000000141EBE4B7;   // 0x0000000141EBE4B7
struct View_1406B2F30;
void sub_000000014067F7A0(View_1406B2F30* pView, int nId, bool bForce, bool bNotify);   // 0x000000014067F7A0
void sub_000000014067FF80(void* pView);   // 0x000000014067FF80
struct Panel_140CD1300 { char aUnk000[0x101]; bool bActive; char aUnk102[0x148-0x102]; int nId; };
struct Owner_140CD1300 { char aUnk000[0x55C]; int nId; char aUnk560[0x598-0x560]; Panel_140CD1300* pPanel; };
void sub_0000000140CD13C0(Owner_140CD1300* pOwner);   // 0x0000000140CD13C0
// 0x0000000140CD1300
void sub_0000000140CD1300(Owner_140CD1300* pOwner)
{
    if (g_0000000141EBE4B7)
        sub_0000000140CD13C0(pOwner);
    if (!pOwner->pPanel)
        return;
    if (g_0000000141EBE4B7 && pOwner->pPanel->bActive && pOwner->pPanel->nId != pOwner->nId)
        sub_000000014067F7A0((View_1406B2F30*)pOwner->pPanel, pOwner->nId, true, true);
    if (pOwner->pPanel->nId == pOwner->nId)
        sub_000000014067FF80(pOwner->pPanel);
}
