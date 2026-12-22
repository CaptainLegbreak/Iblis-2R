struct EnumType_000000014014D5A0
{
    void* pVtbl;                                // 0x00
    void* p08;                                  // 0x08
    EnumType_000000014014D5A0* pBase;           // 0x10
};
EnumType_000000014014D5A0* sub_00000001406752B0();   // 0x00000001406752B0
EnumType_000000014014D5A0* sub_000000014066E1E0();   // 0x000000014066E1E0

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
    virtual EnumType_000000014014D5A0* GetType();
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

struct Focus_1406718F0
{
    char unk0x000[0x188];
    Widget* pFocused;                           // 0x188
};
struct UI : Widget
{
    char unk0x68[0xD0 - 0x68];
    Focus_1406718F0* group;                     // 0xD0
};
extern UI* g_0000000141EF6910;   // 0x0000000141EF6910
Widget* sub_000000014068FC60(UI* pUI, const char* szName);   // 0x000000014068FC60

inline bool IsA_1406718F0(Widget* pWidget, EnumType_000000014014D5A0* (*pfnType)())
{
    if (!pWidget)
        return false;
    EnumType_000000014014D5A0* pWanted = pfnType();
    for (EnumType_000000014014D5A0* pType = pWidget->GetType(); pType; pType = pType->pBase)
    {
        if (pType == pWanted)
            return true;
    }
    return false;
}

// Whether the widget may take input: when a modal is open (or the blocking panel is up without a confirmation), only
// a widget whose owning window has focus may.
// 0x00000001406718F0
bool sub_00000001406718F0(Widget* pWidget)
{
    bool bModalOpen = false;
    if (g_0000000141EF6910)
    {
        for (int i = 0; !bModalOpen; ++i)
        {
            if (!(i < g_0000000141EF6910->count))
                break;
            Widget* pChild = g_0000000141EF6910->At(i);
            if (IsA_1406718F0(pChild, sub_00000001406752B0))
                bModalOpen = pChild->visible;
        }
    }
    if (!bModalOpen)
    {
        Widget* pConfirm;
        bool bConfirmation = g_0000000141EF6910 && (pConfirm = sub_000000014068FC60(g_0000000141EF6910, "ConfirmationModal")) && pConfirm->visible;
        Widget* pBlocking;
        if (!g_0000000141EF6910 || !(pBlocking = sub_000000014068FC60(g_0000000141EF6910, "BlockingPanel")) || !pBlocking->visible || bConfirmation)
            return true;
    }
    Widget* pWindow = pWidget->pParent;
    while (!IsA_1406718F0(pWindow, sub_000000014066E1E0))
        pWindow = pWindow->pParent;
    return g_0000000141EF6910->group->pFocused == pWindow;
}
