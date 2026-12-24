extern char g_0000000141DCF25F;   // 0x0000000141DCF25F

struct View_140643740
{
    char unk0x000[0x101];
    bool bActive;   // 0x101
    char unk0x102[0x0E];
    bool bSelecting;   // 0x110
    char unk0x111[0x37];
    int nId;   // 0x148
};

struct Object_140C38410;
void sub_0000000140C38410(Object_140C38410* pObject);   // 0x0000000140C38410
void sub_000000014060FE50(View_140643740* pView, int nId, bool bForce, bool bNotify);   // 0x000000014060FE50
struct Owner_67FF80;
void sub_00000001406105E0(Owner_67FF80* owner);   // 0x00000001406105E0

struct Panel_0000000140C38310
{
    char unk0x000[0x55C];
    int nViewId;                            // 0x55C
    char unk0x560[0x598 - 0x560];
    View_140643740* pView;                  // 0x598
    char unk0x5A0[0x8B8 - 0x5A0];
    int n8B8;                               // 0x8B8
};

// Syncs the panel's view to its id (when the feature flag is on) and refreshes it if the ids agree.
// 0x0000000140C38310
void sub_0000000140C38310(Panel_0000000140C38310* pPanel)
{
    if (g_0000000141DCF25F && pPanel->n8B8 == 0)
        sub_0000000140C38410((Object_140C38410*)pPanel);
    if (View_140643740* pView = pPanel->pView)
    {
        if (g_0000000141DCF25F && pView->bActive && pView->nId != pPanel->nViewId)
            sub_000000014060FE50(pView, pPanel->nViewId, true, true);
        if (pPanel->pView->nId == pPanel->nViewId)
            sub_00000001406105E0((Owner_67FF80*)pPanel->pView);
    }
}
