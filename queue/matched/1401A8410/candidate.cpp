struct Widget;
struct WidgetType
{
    char _unk0x00[0x10];
    WidgetType* parent;                     // 0x10
};
struct Widget
{
    virtual void Slot00(); virtual void Slot08(); virtual void Slot10(); virtual void Slot18(); virtual void Slot20(); virtual void Slot28();
    virtual void Slot30(); virtual void Slot38(); virtual void Slot40();
    virtual void Slot48(bool bOn);          // vtable +0x48
    virtual void Slot50(bool bOn);          // vtable +0x50
    virtual WidgetType* type();             // vtable +0x58
};
Widget* sub_00000001405F7C10(Widget* pRoot, const char* szName);   // 0x00000001405F7C10
// iblis: differs this unit declares it on its own view of the same types
Widget* UI_FindDescendantByName(Widget* pRoot, const char* szName);   // 0x00000001405F7CC0
WidgetType* sub_00000001405FC540();   // 0x00000001405FC540
WidgetType* sub_00000001405F72B0();   // 0x00000001405F72B0

struct String_1400357E0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    char _unk0x10[0x18];
    String_1400357E0& assign(const char* pText, unsigned long long nLength);   // 0x00000001400648B0
};
struct sub_00000001405FC700_Panel;
void sub_00000001405F42B0(void* pBuffer, void* pSource, void* pExtra);   // 0x00000001405F42B0
void sub_00000001405FC1C0(sub_00000001405FC700_Panel* pThis);   // 0x00000001405FC1C0

struct ImageWidget_1401A8410 : Widget
{
    char _unk0x08[0x80];
    void* pActive;                          // 0x88
    char _unk0x90[0x78];
    String_1400357E0 sSource;               // 0x108
    char aBuffer[0x64];                     // 0x130

    __forceinline void SetSource(const String_1400357E0& s)
    {
        sSource.assign(s.pData, s.nSize);
        sub_00000001405F42B0(aBuffer, s.pData, nullptr);
        pActive = aBuffer;
        sub_00000001405FC1C0((sub_00000001405FC700_Panel*)this);
    }
};

struct BankPanel_1401A8410 : Widget
{
    char _unk0x08[0x170];
    String_1400357E0 aBackgrounds[5];       // 0x178
};
unsigned char UI_BankPanelGetSelectedTab(Widget* pPanel);   // 0x00000001401A79E0
// iblis: differs the tab is a number from 0 to 4, which the definition returns through a bool
void sub_00000001401A8660(BankPanel_1401A8410* pPanel);   // 0x00000001401A8660
// iblis: differs this unit declares it on its own view of the same types

static __forceinline Widget* UI_CastWidget(Widget* pWidget, WidgetType* (*pfnType)())
{
    if (pWidget)
    {
        WidgetType* const pWanted = pfnType();
        for (WidgetType* p = pWidget->type(); p; p = p->parent)
        {
            if (p == pWanted)
                return pWidget;
        }
    }
    return nullptr;
}
static __forceinline bool HasBackgrounds(const BankPanel_1401A8410* pPanel)
{
    for (const String_1400357E0& s : pPanel->aBackgrounds) { if (s.nSize) return true; } return false;
}
static __forceinline void SetShown(Widget* p, bool b)
{
    if (p)
    {
        p->Slot50(b);
        p->Slot48(b);
    }
}

// Shows the background picture of the bank panel's selected tab, and the shared stash's page buttons on its own tab only.
// 0x00000001401A8410
void sub_00000001401A8410(BankPanel_1401A8410* pPanel)
{
    ImageWidget_1401A8410* pImage = (ImageWidget_1401A8410*)UI_CastWidget(sub_00000001405F7C10(pPanel, "background"), sub_00000001405FC540);
    if (!pImage || !HasBackgrounds(pPanel))
        return;
    Widget* pShared = UI_CastWidget(UI_FindDescendantByName(pPanel, "SharedStashTabContainer"), sub_00000001405F72B0);
    SetShown(pShared, false);
    switch (UI_BankPanelGetSelectedTab(pPanel))
    {
    case 0:
        pImage->SetSource(pPanel->aBackgrounds[0]);
        break;
    case 1:
        pImage->SetSource(pPanel->aBackgrounds[1]);
        SetShown(pShared, true);
        if (pShared) sub_00000001401A8660(pPanel);
        break;
    case 2:
        pImage->SetSource(pPanel->aBackgrounds[2]);
        break;
    case 3:
        pImage->SetSource(pPanel->aBackgrounds[3]);
        break;
    case 4:
        pImage->SetSource(pPanel->aBackgrounds[4]);
        break;
    }
}
