struct View_1406B2F30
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
Owner_1406B2F30* sub_00000001406800D0(View_1406B2F30* pView);   // 0x00000001406800D0
void sub_000000014067F7A0(View_1406B2F30* pView, int nId, bool bForce, bool bNotify);   // 0x000000014067F7A0
void sub_000000014067FF80(void* pView);   // 0x000000014067FF80

// Re-targets the view at its current owner, or clears its selection when there is none.
// 0x000000014067FF10
void sub_000000014067FF10(View_1406B2F30* pView, bool bKeep)
{
    Owner_1406B2F30* pOwner = sub_00000001406800D0(pView);
    if (pOwner)
    {
        sub_000000014067F7A0(pView, pOwner->nId, !bKeep, true);
        return;
    }
    if (pView->bSelecting && pView->nId != -1)
    {
        pView->nId = -1;
        sub_000000014067FF80(pView);
    }
}
