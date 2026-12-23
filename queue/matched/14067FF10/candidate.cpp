struct Widget_1406800D0
{
    char unk0x000[0x101];
    bool bActive;   // 0x101
    char unk0x102[0x0E];
    bool bSelecting;   // 0x110
    char unk0x111[0x37];
    int nId;   // 0x148
};
struct Owner_1406B2F30
{
    char unk0x000[0x55C];
    int nId;   // 0x55C
};
Widget_1406800D0* sub_00000001406800D0(Widget_1406800D0* root);   // 0x00000001406800D0
void sub_000000014067F7A0(Widget_1406800D0* pView, int nId, bool bForce, bool bNotify);   // 0x000000014067F7A0
struct Owner_67FF80;
void sub_000000014067FF80(Owner_67FF80* owner);   // 0x000000014067FF80

// Re-targets the view at its current owner, or clears its selection when there is none.
// 0x000000014067FF10
void sub_000000014067FF10(Widget_1406800D0* pView, bool bKeep)
{
    Owner_1406B2F30* pOwner = ((Owner_1406B2F30*)sub_00000001406800D0(pView));
    if (pOwner)
    {
        sub_000000014067F7A0(pView, pOwner->nId, !bKeep, true);
        return;
    }
    if (pView->bSelecting && pView->nId != -1)
    {
        pView->nId = -1;
        sub_000000014067FF80((Owner_67FF80*)pView);
    }
}
