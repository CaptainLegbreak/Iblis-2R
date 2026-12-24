struct EnumType_0000000140122310
{
    void* pVtbl;                                // 0x00
    void* p08;                                  // 0x08
    EnumType_0000000140122310* pBase;           // 0x10
};
EnumType_0000000140122310* sub_0000000140605A00();   // 0x0000000140605A00
EnumType_0000000140122310* sub_00000001405FE8A0();   // 0x00000001405FE8A0

struct Widget
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual EnumType_0000000140122310* GetType();
    char unk0x08[0x28];
    Widget* pParent;                            // 0x30
    char unk0x38[0x19];
    bool visible;                               // 0x51
    char unk0x52[6];
    Widget** begin;                             // 0x58
    unsigned long long count;                   // 0x60

    Widget* At(int nIndex) const
    {
        if (nIndex >= 0 && (unsigned long long)(unsigned int)nIndex < count)
            return begin[nIndex];
        return nullptr;
    }
};

struct Focus_140602040
{
    char unk0x000[0x188];
    Widget* pFocused;                           // 0x188
};
struct UI : Widget
{
    char unk0x68[0xD0 - 0x68];
    Focus_140602040* group;                     // 0xD0
};
extern UI* g_0000000141E076A8;   // 0x0000000141E076A8
Widget* sub_0000000140620140(UI* pUI, const char* szName);   // 0x0000000140620140

inline bool IsA_140602040(Widget* pWidget, EnumType_0000000140122310* (*pfnType)())
{
    if (!pWidget)
        return false;
    EnumType_0000000140122310* pWanted = pfnType();
    for (EnumType_0000000140122310* pType = pWidget->GetType(); pType; pType = pType->pBase)
    {
        if (pType == pWanted)
            return true;
    }
    return false;
}

// Whether the widget may take input: when a modal is open (or the blocking panel is up without a confirmation), only
// a widget whose owning window has focus may.
// 0x0000000140602040
bool sub_0000000140602040(Widget* pWidget)
{
    bool bModalOpen = false;
    if (g_0000000141E076A8)
    {
        for (int i = 0; !bModalOpen; ++i)
        {
            if (!(i < g_0000000141E076A8->count))
                break;
            Widget* pChild = g_0000000141E076A8->At(i);
            if (IsA_140602040(pChild, sub_0000000140605A00))
                bModalOpen = pChild->visible;
        }
    }
    if (!bModalOpen)
    {
        Widget* pConfirm;
        bool bConfirmation = g_0000000141E076A8 && (pConfirm = sub_0000000140620140(g_0000000141E076A8, "ConfirmationModal")) && pConfirm->visible;
        Widget* pBlocking;
        if (!g_0000000141E076A8 || !(pBlocking = sub_0000000140620140(g_0000000141E076A8, "BlockingPanel")) || !pBlocking->visible || bConfirmation)
            return true;
    }
    Widget* pWindow = pWidget->pParent;
    while (!IsA_140602040(pWindow, sub_00000001405FE8A0))
        pWindow = pWindow->pParent;
    return g_0000000141E076A8->group->pFocused == pWindow;
}
