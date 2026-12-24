// Closes the panel when open: drops the pending request, clears the target's name and releases it, tells the UI,
// and if the panel holds the current selection, clears that selection.
struct Target_0000000140C373F0 { char aUnk00[0x88]; char tName[1]; };
void sub_0000000140607800(Target_0000000140C373F0*);   // 0x0000000140607800
// iblis: differs its definition is a member function (Panel_140607800); the object is passed as this, in rcx
struct String_1400357E0
{
    String_1400357E0& assign(const char* pText, unsigned long long nLength);   // 0x00000001400648B0
};
void sub_00000001400F0710(void* pOwner, int nArg1, int nArg2, int nReason);   // 0x00000001400F0710
// The third argument is never set at any call site (LTCG dropped it, build/ltcg_dropped_args.json); its value here is a placeholder.
extern void* g_0000000141E75998;   // 0x0000000141E75998

struct SelectionGroup_1405EDCB0;
struct SelectionWidget_1405EDCB0;
void sub_00000001405EDCB0(SelectionGroup_1405EDCB0*, SelectionWidget_1405EDCB0*, SelectionWidget_1405EDCB0*);   // 0x00000001405EDCB0
struct Selection_140C76E60
{
    unsigned char pad000[0x180];
    unsigned char tGroup[0x8];              // 0x180
    SelectionWidget_1405EDCB0* pCurrent;    // 0x188
    void* pFocus;                           // 0x190
};
struct UI;
struct UIVtbl_140C76E60
{
    void* aSlots[4];
    void (*Notify)(UI* pThis, void* pPanel);   // 0x20
};
struct UI
{
    UIVtbl_140C76E60* pVtbl;
    unsigned char pad08[0xD0 - 0x8];
    Selection_140C76E60* group;             // 0xD0
};
extern UI* g_0000000141E076A8;   // 0x0000000141E076A8

struct Panel_140C76E60
{
    unsigned char pad000[0xC0];
    void* pFocus;                           // 0xC0
    unsigned char pad0C8[0xD8 - 0xC8];
    unsigned char tNotice[0x10C - 0xD8];    // 0xD8
    bool bOpen;                             // 0x10C
    unsigned char pad10D[0x3];
    Target_0000000140C373F0* pTarget;       // 0x110
};

// 0x0000000140C76E60
void sub_0000000140C76E60(Panel_140C76E60* pPanel)
{
    if (!pPanel->bOpen)
        return;
    sub_00000001400F0710(g_0000000141E75998, 0, 0, 4);
    Target_0000000140C373F0* pTarget = pPanel->pTarget;
    g_0000000141E75998 = nullptr;
    if (pTarget)
    {
        ((String_1400357E0*)(pTarget->tName))->assign("", 0);
        sub_0000000140607800(pTarget);
    }
    UI* pUI = g_0000000141E076A8;
    pPanel->bOpen = false;
    if (pUI)
    {
        pUI->pVtbl->Notify(pUI, pPanel->tNotice);
        pUI = g_0000000141E076A8;
    }
    if (pPanel->pFocus)
    {
        Selection_140C76E60* pSelection = pUI->group;
        if (pSelection->pFocus == pPanel->pFocus)
            sub_00000001405EDCB0((SelectionGroup_1405EDCB0*)pSelection->tGroup, pSelection->pCurrent, nullptr);
    }
}
