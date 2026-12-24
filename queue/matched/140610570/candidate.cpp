struct Widget_140610730
{
    char unk0x000[0x101];
    bool bActive;   // 0x101
    char unk0x102[0x0E];
    bool bSelecting;   // 0x110
    char unk0x111[0x37];
    int nId;   // 0x148
};
struct Owner_140643740
{
    char unk0x000[0x55C];
    int nId;   // 0x55C
};
Widget_140610730* sub_0000000140610730(Widget_140610730* root);   // 0x0000000140610730
void sub_000000014060FE50(Widget_140610730* pView, int nId, bool bForce, bool bNotify);   // 0x000000014060FE50
struct Owner_67FF80;
void sub_00000001406105E0(Owner_67FF80* owner);   // 0x00000001406105E0

// Re-targets the view at its current owner, or clears its selection when there is none.
// 0x0000000140610570
void sub_0000000140610570(Widget_140610730* pView, bool bKeep)
{
    Owner_140643740* pOwner = ((Owner_140643740*)sub_0000000140610730(pView));
    if (pOwner)
    {
        sub_000000014060FE50(pView, pOwner->nId, !bKeep, true);
        return;
    }
    if (pView->bSelecting && pView->nId != -1)
    {
        pView->nId = -1;
        sub_00000001406105E0((Owner_67FF80*)pView);
    }
}
