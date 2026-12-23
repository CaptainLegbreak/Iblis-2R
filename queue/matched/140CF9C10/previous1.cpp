// Closes the panel when open: drops the pending request, clears the target's name and releases it, tells the UI,
// and if the panel holds the current selection, clears that selection.
struct Target_0000000140CB3B10 { char aUnk00[0x88]; char tName[1]; };
void sub_00000001406770C0(Target_0000000140CB3B10*);   // 0x00000001406770C0
// iblis: differs its definition is a member function (Panel_1406770C0); the object is passed as this, in rcx
void sub_0000000140069E00(void* pString, const char* pText, unsigned long long nLength);   // 0x0000000140069E00
extern const char g_00000001415F6C40[];   // 0x00000001415F6C40
void sub_000000014010FAC0(void* pOwner, int nArg1, int nArg2, int nReason);   // 0x000000014010FAC0
// The third argument is never set at any call site (LTCG dropped it, build/ltcg_dropped_args.json); its value here is a placeholder.
extern void* g_0000000141F64C08;   // 0x0000000141F64C08

struct SelectionGroup_14065D670;
struct SelectionWidget_14065D670;
void sub_000000014065D670(SelectionGroup_14065D670*, SelectionWidget_14065D670*, SelectionWidget_14065D670*);   // 0x000000014065D670
struct Selection_140CF9C10
{
    unsigned char pad000[0x180];
    unsigned char tGroup[0x8];              // 0x180
    SelectionWidget_14065D670* pCurrent;    // 0x188
    void* pFocus;                           // 0x190
};
struct UI;
struct UIVtbl_140CF9C10
{
    void* aSlots[4];
    void (*Notify)(UI* pThis, void* pPanel);   // 0x20
};
struct UI
{
    UIVtbl_140CF9C10* pVtbl;
    unsigned char pad08[0xD0 - 0x8];
    Selection_140CF9C10* group;             // 0xD0
};
extern UI* g_0000000141EF6910;   // 0x0000000141EF6910

struct Panel_140CF9C10
{
    unsigned char pad000[0xC0];
    void* pFocus;                           // 0xC0
    unsigned char pad0C8[0xD8 - 0xC8];
    unsigned char tNotice[0x10C - 0xD8];    // 0xD8
    bool bOpen;                             // 0x10C
    unsigned char pad10D[0x3];
    Target_0000000140CB3B10* pTarget;       // 0x110
};

// 0x0000000140CF9C10
void sub_0000000140CF9C10(Panel_140CF9C10* pPanel)
{
    if (!pPanel->bOpen)
        return;
    sub_000000014010FAC0(g_0000000141F64C08, 0, 1, 4);
    Target_0000000140CB3B10* pTarget = pPanel->pTarget;
    g_0000000141F64C08 = nullptr;
    if (pTarget)
    {
        sub_0000000140069E00(pTarget->tName, g_00000001415F6C40, 0);
        sub_00000001406770C0(pTarget);
    }
    UI* pUI = g_0000000141EF6910;
    pPanel->bOpen = false;
    if (pUI)
    {
        pUI->pVtbl->Notify(pUI, pPanel->tNotice);
        pUI = g_0000000141EF6910;
    }
    if (pPanel->pFocus)
    {
        Selection_140CF9C10* pSelection = pUI->group;
        if (pSelection->pFocus == pPanel->pFocus)
            sub_000000014065D670((SelectionGroup_14065D670*)pSelection->tGroup, pSelection->pCurrent, nullptr);
    }
}
