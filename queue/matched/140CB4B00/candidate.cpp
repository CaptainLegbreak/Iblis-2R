extern char g_0000000141EBE4B7;   // 0x0000000141EBE4B7

struct View_1406B2F30
{
    char unk0x000[0x101];
    bool bActive;   // 0x101
    char unk0x102[0x0E];
    bool bSelecting;   // 0x110
    char unk0x111[0x37];
    int nId;   // 0x148
};

struct Object_140CB4C00;
void sub_0000000140CB4C00(Object_140CB4C00* pObject);   // 0x0000000140CB4C00
void sub_000000014067F7A0(View_1406B2F30* pView, int nId, bool bForce, bool bNotify);   // 0x000000014067F7A0
struct Owner_67FF80;
void sub_000000014067FF80(Owner_67FF80* owner);   // 0x000000014067FF80

struct Panel_0000000140CB4B00
{
    char unk0x000[0x55C];
    int nViewId;                            // 0x55C
    char unk0x560[0x598 - 0x560];
    View_1406B2F30* pView;                  // 0x598
    char unk0x5A0[0x8B8 - 0x5A0];
    int n8B8;                               // 0x8B8
};

// Syncs the panel's view to its id (when the feature flag is on) and refreshes it if the ids agree.
// 0x0000000140CB4B00
void sub_0000000140CB4B00(Panel_0000000140CB4B00* pPanel)
{
    if (g_0000000141EBE4B7 && pPanel->n8B8 == 0)
        sub_0000000140CB4C00((Object_140CB4C00*)pPanel);
    if (View_1406B2F30* pView = pPanel->pView)
    {
        if (g_0000000141EBE4B7 && pView->bActive && pView->nId != pPanel->nViewId)
            sub_000000014067F7A0(pView, pPanel->nViewId, true, true);
        if (pPanel->pView->nId == pPanel->nViewId)
            sub_000000014067FF80((Owner_67FF80*)pPanel->pView);
    }
}
